#include "kway_sort.h"

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

typedef struct {
    int value;
    size_t run_id;
} HeapNode;

typedef struct {
    HeapNode *items;
    size_t size;
    size_t capacity;
} MinHeap;

typedef struct {
    char **items;
    size_t count;
    size_t capacity;
} RunList;

static unsigned long long g_temp_counter = 0;

/*
 * Create a unique temporary file in the same directory as base_path.
 * Uses C11 exclusive creation ("wbx") via tape_stream_open so an existing file
 * is never truncated, and applies the requested IOConfig buffer size.
 */
static char *create_temp_file_near(const char *base_path,
                                   size_t pass,
                                   size_t index,
                                   const IOConfig *config,
                                   TapeStream *tape_out) {
    const char *last_sep;
    size_t directory_length;
    const char *separator;
    size_t attempt;

    if (base_path == NULL || tape_out == NULL) return NULL;
    tape_out->stream = NULL;
    tape_out->buffer = NULL;

    last_sep = strrchr(base_path, '/');
#ifdef _WIN32
    {
        const char *backslash = strrchr(base_path, '\\');
        if (backslash != NULL && (last_sep == NULL || backslash > last_sep))
            last_sep = backslash;
    }
#endif
    if (last_sep != NULL) {
        directory_length = (size_t)(last_sep - base_path) + 1;
        if (directory_length > (size_t)INT_MAX) return NULL;
        separator = "";
    } else {
        directory_length = 0;
#ifdef _WIN32
        separator = ".\\";
#else
        separator = "./";
#endif
    }

    for (attempt = 0; attempt < 10000; ++attempt) {
        struct timespec now;
        unsigned long long serial = ++g_temp_counter;
        unsigned long long seconds;
        unsigned long long nanoseconds;
        int needed;
        char *path;

        if (timespec_get(&now, TIME_UTC) == TIME_UTC) {
            seconds = (unsigned long long)now.tv_sec;
            nanoseconds = (unsigned long long)now.tv_nsec;
        } else {
            seconds = (unsigned long long)time(NULL);
            nanoseconds = 0;
        }

        needed = snprintf(NULL, 0,
                          "%.*s%s.extsort_%llu_%llu_%llu_%zu_%zu.tmp",
                          (int)directory_length, base_path, separator,
                          seconds, nanoseconds, serial, pass, index);
        if (needed < 0) return NULL;
        path = (char *)malloc((size_t)needed + 1);
        if (path == NULL) return NULL;
        if (snprintf(path, (size_t)needed + 1,
                     "%.*s%s.extsort_%llu_%llu_%llu_%zu_%zu.tmp",
                     (int)directory_length, base_path, separator,
                     seconds, nanoseconds, serial, pass, index) != needed) {
            free(path);
            return NULL;
        }

        errno = 0;
        if (tape_stream_open(tape_out, path, "wbx", config)) {
            return path;
        }
        {
            int saved_errno = errno;
            free(path);
            if (saved_errno != EEXIST) {
                errno = saved_errno;
                return NULL;
            }
        }
    }
    errno = EEXIST;
    return NULL;
}

static bool run_list_push_owned(RunList *list, char *path) {
    char **new_items;
    size_t new_capacity;

    if (list == NULL || path == NULL) return false;
    if (list->count == list->capacity) {
        new_capacity = (list->capacity == 0) ? 8 : list->capacity * 2;
        if (new_capacity < list->capacity ||
            new_capacity > ((size_t)-1) / sizeof(*list->items))
            return false;
        new_items = (char **)realloc(list->items, new_capacity * sizeof(*list->items));
        if (new_items == NULL) return false;
        list->items = new_items;
        list->capacity = new_capacity;
    }
    list->items[list->count++] = path;
    return true;
}

static bool remove_owned_file(const char *path, const char *purpose) {
    if (path == NULL) return true;
    if (remove(path) == 0 || errno == ENOENT) return true;
    fprintf(stderr, "Warning: cannot remove %s '%s': %s\n",
            purpose != NULL ? purpose : "temporary file", path, strerror(errno));
    return false;
}

static bool replace_file(const char *source, const char *destination) {
#ifdef _WIN32
    if (MoveFileExA(source, destination,
                    MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0)
        return true;
    fprintf(stderr, "Error: cannot replace output file '%s' (Windows error %lu).\n",
            destination, (unsigned long)GetLastError());
    return false;
#else
    if (rename(source, destination) == 0) return true;
    fprintf(stderr, "Error: cannot replace output file '%s': %s\n",
            destination, strerror(errno));
    return false;
#endif
}

static void run_list_destroy(RunList *list, bool remove_files) {
    size_t i;
    if (list == NULL) return;
    for (i = 0; i < list->count; ++i) {
        if (list->items[i] != NULL) {
            if (remove_files)
                (void)remove_owned_file(list->items[i], "temporary run");
            free(list->items[i]);
        }
    }
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static MinHeap *heap_create(size_t capacity) {
    MinHeap *heap;
    if (capacity == 0 || capacity > ((size_t)-1) / sizeof(HeapNode)) return NULL;
    heap = (MinHeap *)malloc(sizeof(*heap));
    if (heap == NULL) return NULL;
    heap->items = (HeapNode *)malloc(capacity * sizeof(*heap->items));
    if (heap->items == NULL) {
        free(heap);
        return NULL;
    }
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

static bool node_less(HeapNode a, HeapNode b) {
    if (a.value != b.value) return a.value < b.value;
    return a.run_id < b.run_id;
}

static bool heap_insert(MinHeap *heap, HeapNode node) {
    size_t i;
    if (heap == NULL || heap->size >= heap->capacity) return false;
    i = heap->size++;
    heap->items[i] = node;
    while (i > 0) {
        size_t parent = (i - 1) / 2;
        if (!node_less(heap->items[i], heap->items[parent])) break;
        {
            HeapNode temp = heap->items[i];
            heap->items[i] = heap->items[parent];
            heap->items[parent] = temp;
        }
        i = parent;
    }
    return true;
}

static void heapify_down(MinHeap *heap, size_t i) {
    for (;;) {
        size_t smallest = i;
        size_t left = 2 * i + 1;
        size_t right = left + 1;
        if (left < heap->size && node_less(heap->items[left], heap->items[smallest]))
            smallest = left;
        if (right < heap->size && node_less(heap->items[right], heap->items[smallest]))
            smallest = right;
        if (smallest == i) break;
        {
            HeapNode temp = heap->items[i];
            heap->items[i] = heap->items[smallest];
            heap->items[smallest] = temp;
        }
        i = smallest;
    }
}

static HeapNode heap_extract_min(MinHeap *heap) {
    HeapNode result = {0, 0};
    if (heap == NULL || heap->size == 0) return result;
    result = heap->items[0];
    heap->size--;
    if (heap->size > 0) {
        heap->items[0] = heap->items[heap->size];
        heapify_down(heap, 0);
    }
    return result;
}

static void heap_destroy(MinHeap *heap) {
    if (heap != NULL) {
        free(heap->items);
        free(heap);
    }
}

static bool create_initial_runs(const char *input_file, const char *output_file,
                                size_t M, const IOConfig *config,
                                RunList *runs, IOStats *stats) {
    TapeStream input = {0};
    int *buffer = NULL;
    bool ok = false;

    if (M == 0 || M > ((size_t)-1) / sizeof(*buffer)) {
        fprintf(stderr, "Error: M is outside the supported range.\n");
        return false;
    }
    if (!tape_stream_open(&input, input_file, "rb", config)) {
        fprintf(stderr, "Error: cannot open input file '%s': %s\n",
                input_file, strerror(errno));
        return false;
    }
    buffer = (int *)malloc(M * sizeof(*buffer));
    if (buffer == NULL) {
        fprintf(stderr, "Error: cannot allocate the M-sized RAM buffer.\n");
        (void)tape_stream_close(&input);
        return false;
    }

    for (;;) {
        size_t count = 0;
        int status;
        while (count < M) {
            status = tape_stream_read_int(&input, &buffer[count], stats);
            if (status < 0) goto cleanup;
            if (status == 0) break;
            count++;
        }
        if (count == 0) break;

        qsort(buffer, count, sizeof(*buffer), compare_ints);
        {
            TapeStream run_tape = {0};
            char *run_path = create_temp_file_near(output_file, 0, runs->count,
                                                   config, &run_tape);
            size_t i;
            bool write_ok = true;
            if (run_path == NULL || run_tape.stream == NULL) {
                fprintf(stderr, "Error: cannot create a unique temporary run: %s\n",
                        strerror(errno));
                free(run_path);
                goto cleanup;
            }
            for (i = 0; i < count; ++i) {
                if (!tape_stream_write_int(&run_tape, buffer[i], stats)) {
                    write_ok = false;
                    break;
                }
            }
            if (!tape_stream_close(&run_tape)) write_ok = false;
            if (!write_ok) {
                fprintf(stderr, "Error: failed to write a temporary run.\n");
                (void)remove_owned_file(run_path, "temporary run");
                free(run_path);
                goto cleanup;
            }
            if (!run_list_push_owned(runs, run_path)) {
                fprintf(stderr, "Error: cannot grow the temporary-run list.\n");
                (void)remove_owned_file(run_path, "temporary run");
                free(run_path);
                goto cleanup;
            }
        }
        if (count < M) break;
    }
    ok = true;

cleanup:
    free(buffer);
    if (!tape_stream_close(&input)) {
        fprintf(stderr, "Error: failed to close input file '%s'.\n", input_file);
        ok = false;
    }
    return ok;
}

static bool merge_runs(char *const input_runs[], size_t num_runs,
                       const char *temp_base, size_t pass, size_t index,
                       const IOConfig *config, IOStats *stats,
                       char **output_run_path) {
    TapeStream *input_tapes = NULL;
    TapeStream output = {0};
    MinHeap *heap = NULL;
    char *temp_path = NULL;
    bool ok = false;
    size_t i;

    if (output_run_path == NULL || num_runs == 0) return false;
    *output_run_path = NULL;
    if (num_runs > ((size_t)-1) / sizeof(*input_tapes)) return false;
    input_tapes = (TapeStream *)calloc(num_runs, sizeof(*input_tapes));
    if (input_tapes == NULL) {
        fprintf(stderr, "Error: cannot allocate merge input handles.\n");
        goto cleanup;
    }
    heap = heap_create(num_runs);
    if (heap == NULL) {
        fprintf(stderr, "Error: cannot allocate the merge min-heap.\n");
        goto cleanup;
    }

    for (i = 0; i < num_runs; ++i) {
        int value;
        int status;
        if (!tape_stream_open(&input_tapes[i], input_runs[i], "rb", config)) {
            fprintf(stderr, "Error: cannot open temporary run '%s': %s\n",
                    input_runs[i], strerror(errno));
            goto cleanup;
        }
        status = tape_stream_read_int(&input_tapes[i], &value, stats);
        if (status < 0) goto cleanup;
        if (status > 0 && !heap_insert(heap, (HeapNode){value, i})) {
            fprintf(stderr, "Error: merge heap capacity was exceeded.\n");
            goto cleanup;
        }
    }

    temp_path = create_temp_file_near(temp_base, pass, index, config, &output);
    if (temp_path == NULL || output.stream == NULL) {
        fprintf(stderr, "Error: cannot create a unique merge output file: %s\n",
                strerror(errno));
        goto cleanup;
    }

    while (heap->size > 0) {
        HeapNode smallest = heap->items[0];
        int next_value;
        int status;
        if (!tape_stream_write_int(&output, smallest.value, stats)) {
            fprintf(stderr, "Error: failed while writing merge temporary file '%s'.\n",
                    temp_path);
            goto cleanup;
        }
        status = tape_stream_read_int(&input_tapes[smallest.run_id], &next_value, stats);
        if (status < 0) goto cleanup;
        if (status > 0) {
            heap->items[0] = (HeapNode){next_value, smallest.run_id};
            heapify_down(heap, 0);
        } else {
            (void)heap_extract_min(heap);
        }
    }

    if (!tape_stream_close(&output)) {
        fprintf(stderr, "Error: failed to finish merge temporary file '%s'.\n", temp_path);
        goto cleanup;
    }
    ok = true;

cleanup:
    if (output.stream != NULL || output.buffer != NULL) {
        if (!tape_stream_close(&output)) ok = false;
    }
    if (input_tapes != NULL) {
        for (i = 0; i < num_runs; ++i) {
            if (input_tapes[i].stream != NULL || input_tapes[i].buffer != NULL) {
                if (!tape_stream_close(&input_tapes[i])) {
                    fprintf(stderr, "Error: failed to close temporary input run '%s'.\n",
                            input_runs[i]);
                    ok = false;
                }
            }
        }
    }
    if (!ok && temp_path != NULL)
        (void)remove_owned_file(temp_path, "incomplete merge file");
    free(input_tapes);
    heap_destroy(heap);

    if (ok) *output_run_path = temp_path;
    else free(temp_path);
    return ok;
}

static bool create_empty_output(const char *output_file, const IOConfig *config) {
    TapeStream output = {0};
    char *temp_path = create_temp_file_near(output_file, 0, 0, config, &output);
    bool ok;
    if (temp_path == NULL || output.stream == NULL) {
        fprintf(stderr, "Error: cannot create temporary output beside '%s': %s\n",
                output_file, strerror(errno));
        free(temp_path);
        return false;
    }
    ok = tape_stream_close(&output);
    if (!ok) fprintf(stderr, "Error: failed to finish temporary empty output.\n");
    if (ok) ok = replace_file(temp_path, output_file);
    if (!ok) (void)remove_owned_file(temp_path, "temporary output");
    free(temp_path);
    return ok;
}

static bool move_single_run_to_output(const char *run_path, const char *output_file) {
    return replace_file(run_path, output_file);
}

int kway_sort(const char *input_file, const char *output_file,
              size_t M, size_t K, const IOConfig *config, IOStats *stats) {
    RunList current = {0};

    if (stats == NULL) {
        fprintf(stderr, "Error: stats pointer must not be NULL.\n");
        return 0;
    }
    memset(stats, 0, sizeof(*stats));

    if (input_file == NULL || output_file == NULL || M == 0 || K < 2) {
        fprintf(stderr, "Error: input/output paths must be supplied, M must be > 0, and K must be >= 2.\n");
        return 0;
    }

    if (!create_initial_runs(input_file, output_file, M, config, &current, stats)) {
        run_list_destroy(&current, true);
        return 0;
    }
    stats->initial_runs = current.count;
    stats->total_passes = 1;

    if (current.count == 0) {
        bool ok = create_empty_output(output_file, config);
        run_list_destroy(&current, false);
        return ok ? 1 : 0;
    }
    if (current.count == 1) {
        bool ok = move_single_run_to_output(current.items[0], output_file);
        if (ok) {
            free(current.items[0]);
            current.items[0] = NULL;
        }
        run_list_destroy(&current, !ok);
        return ok ? 1 : 0;
    }

    while (current.count > 1) {
        RunList next = {0};
        size_t i;
        bool final_pass = current.count <= K;

        if (final_pass) {
            char *final_path = NULL;
            bool merged = merge_runs(current.items, current.count, output_file,
                                     stats->merge_passes + 1, 0, config, stats, &final_path);
            if (merged) merged = replace_file(final_path, output_file);
            if (!merged && final_path != NULL)
                (void)remove_owned_file(final_path, "final temporary output");
            free(final_path);
            run_list_destroy(&current, true);
            if (!merged) return 0;
            stats->merge_passes++;
            stats->total_passes++;
            return 1;
        }

        for (i = 0; i < current.count; i += K) {
            size_t group_count = current.count - i;
            if (group_count > K) group_count = K;

            if (group_count == 1) {
                char *path = current.items[i];
                if (!run_list_push_owned(&next, path)) {
                    fprintf(stderr, "Error: cannot grow the next-run list.\n");
                    run_list_destroy(&next, true);
                    run_list_destroy(&current, true);
                    return 0;
                }
                current.items[i] = NULL;
            } else {
                char *new_path = NULL;
                if (!merge_runs(&current.items[i], group_count, output_file,
                                stats->merge_passes + 1, next.count,
                                config, stats, &new_path)) {
                    run_list_destroy(&next, true);
                    run_list_destroy(&current, true);
                    return 0;
                }
                if (!run_list_push_owned(&next, new_path)) {
                    fprintf(stderr, "Error: cannot grow the next-run list.\n");
                    (void)remove_owned_file(new_path, "new merge run");
                    free(new_path);
                    run_list_destroy(&next, true);
                    run_list_destroy(&current, true);
                    return 0;
                }
                {
                    size_t j;
                    for (j = 0; j < group_count; ++j) {
                        (void)remove_owned_file(current.items[i + j], "consumed input run");
                        free(current.items[i + j]);
                        current.items[i + j] = NULL;
                    }
                }
            }
        }

        run_list_destroy(&current, true);
        current = next;
        stats->merge_passes++;
        stats->total_passes++;
    }

    if (current.count == 1) {
        bool ok = move_single_run_to_output(current.items[0], output_file);
        if (ok) {
            free(current.items[0]);
            current.items[0] = NULL;
        }
        run_list_destroy(&current, !ok);
        return ok ? 1 : 0;
    }
    run_list_destroy(&current, true);
    return create_empty_output(output_file, config) ? 1 : 0;
}
