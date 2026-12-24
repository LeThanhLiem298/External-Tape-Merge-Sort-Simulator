#include "polyphase_sort.h"
#include "polyphase_tape.h"

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

// Compare integers without risking overflow.
static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;

    return (a > b) - (a < b);
}

// Sort chunks of up to M integers and write length-prefixed runs.
static bool create_initial_runs(
    TapeStream *input,
    TapeStream *run_tape,
    size_t M,
    IOStats *stats
) {
    int *values;
    bool ok = true;

    if (input == NULL || run_tape == NULL || stats == NULL ||
        input->stream == NULL || run_tape->stream == NULL ||
        M == 0 || M > INT_MAX ||
        M > SIZE_MAX / sizeof(int)) {
        return false;
    }

    values = malloc(M * sizeof(int));
    if (values == NULL)
        return false;

    for (;;) {
        size_t count = 0;
        int status = 1;

        while (count < M) {
            status = tape_read_int(
                input->stream,
                &values[count],
                stats
            );

            if (status != 1)
                break;

            count++;
        }

        if (status < 0) {
            ok = false;
            break;
        }

        if (count == 0)
            break;

        qsort(values, count, sizeof(int), compare_ints);

        if (!polyphase_write_run_header(
                run_tape->stream,
                (int)count,
                stats)) {
            ok = false;
            break;
        }

        for (size_t i = 0; i < count; i++) {
            if (!tape_write_int(run_tape->stream, values[i], stats)) {
                ok = false;
                break;
            }
        }

        if (!ok)
            break;

        stats->initial_runs++;

        if (status == 0)
            break;
    }

    free(values);
    return ok;
}


// Find consecutive Fibonacci counts covering the initial runs.
static bool find_tape_run_counts(
    size_t run_count,
    size_t *runs_a,
    size_t *runs_b
) {
    size_t a = 1;
    size_t b = 1;

    if (runs_a == NULL || runs_b == NULL)
        return false;

    if (run_count == 0) {
        *runs_a = 0;
        *runs_b = 0;
        return true;
    }
    if (run_count == 1) {
    *runs_a = 1;
    *runs_b = 0;
    return true;
    }

    while (a + b < run_count) {
        size_t next_a;

        if (a > SIZE_MAX - b)
            return false;

        next_a = a + b;
        b = a;
        a = next_a;
    }

    *runs_a = a;
    *runs_b = b;
    return true;
}

// Copy one length-prefixed run to another stream.
static bool copy_run(
    PolyphaseTapeReader *reader,
    FILE *destination,
    IOStats *stats
) {
    int value;
    int status;

    if (polyphase_begin_run(reader) != 1)
        return false;

    if (!polyphase_write_run_header(destination, reader->remaining, stats))
        return false;

    while ((status = polyphase_read_value(reader, &value)) == 1) {
        if (!tape_write_int(destination, value, stats))
            return false;
    }

    return status == 0;
}

// Distribute runs across two tapes, adding empty runs as needed.
static bool distribute_runs(
    TapeStream *run_spool,
    TapeStream *tape_a,
    TapeStream *tape_b,
    size_t run_count,
    IOStats *stats,
    size_t *runs_a,
    size_t *runs_b
) {
    PolyphaseTapeReader reader;
    size_t dummy_runs;

    if (run_spool == NULL || tape_a == NULL || tape_b == NULL ||
        run_spool->stream == NULL || tape_a->stream == NULL ||
        tape_b->stream == NULL || stats == NULL ||
        runs_a == NULL || runs_b == NULL)
        return false;

    if (!find_tape_run_counts(run_count, runs_a, runs_b))
        return false;

    dummy_runs = *runs_a + *runs_b - run_count;

    if (fseek(run_spool->stream, 0, SEEK_SET) != 0)
        return false;

    reader.stream = run_spool->stream;
    reader.stats = stats;
    reader.remaining = 0;

    for (size_t i = 0; i < *runs_a; i++) {
        if (dummy_runs > 0) {
            if (!polyphase_write_run_header(tape_a->stream, 0, stats))
                return false;
            dummy_runs--;
        } else if (!copy_run(&reader, tape_a->stream, stats)) {
            return false;
        }
    }

    for (size_t i = 0; i < *runs_b; i++) {
        if (dummy_runs > 0) {
            if (!polyphase_write_run_header(tape_b->stream, 0, stats))
                return false;
            dummy_runs--;
        } else if (!copy_run(&reader, tape_b->stream, stats)) {
            return false;
        }
    }

    if (fflush(tape_a->stream) != 0 || fflush(tape_b->stream) != 0)
        return false;

    if (fseek(tape_a->stream, 0, SEEK_SET) != 0 ||
        fseek(tape_b->stream, 0, SEEK_SET) != 0)
        return false;

    return true;
}

// Merge one run from each input tape into the output tape.
static bool merge_one_run(
    PolyphaseTapeReader *reader_a,
    PolyphaseTapeReader *reader_b,
    FILE *output,
    IOStats *stats,
    unsigned long long *merged_values
) {
    int value_a = 0;
    int value_b = 0;
    int status_a;
    int status_b;
    int output_length;

    if (reader_a == NULL || reader_b == NULL ||
        reader_a->stream == NULL || reader_b->stream == NULL ||
        output == NULL || stats == NULL || merged_values == NULL)
        return false;

    if (polyphase_begin_run(reader_a) != 1 ||
        polyphase_begin_run(reader_b) != 1)
        return false;

    if (reader_a->remaining > INT_MAX - reader_b->remaining)
        return false;

    output_length = reader_a->remaining + reader_b->remaining;

    if (!polyphase_write_run_header(output, output_length, stats))
        return false;

    status_a = polyphase_read_value(reader_a, &value_a);
    status_b = polyphase_read_value(reader_b, &value_b);

    while (status_a == 1 || status_b == 1) {
        if (status_a < 0 || status_b < 0)
            return false;

        if (status_b != 1 ||
            (status_a == 1 && value_a <= value_b)) {
            if (!tape_write_int(output, value_a, stats))
                return false;

            status_a = polyphase_read_value(reader_a, &value_a);
        } else {
            if (!tape_write_int(output, value_b, stats))
                return false;

            status_b = polyphase_read_value(reader_b, &value_b);
        }
    }

    if (status_a != 0 || status_b != 0)
        return false;

    *merged_values += (unsigned long long)output_length;
    return true;
}

// Rotate tape roles until one run remains and return its tape index.
static int run_polyphase_phases(
    TapeStream tapes[3],
    size_t run_counts[3],
    IOStats *stats
) {
    if (tapes == NULL || run_counts == NULL || stats == NULL)
        return -1;

    while (run_counts[0] + run_counts[1] + run_counts[2] > 1) {
        unsigned long long phase_values = 0;
        size_t output_index = 0;
        size_t input_a_index;
        size_t input_b_index;
        size_t pairs;
        PolyphaseTapeReader reader_a;
        PolyphaseTapeReader reader_b;

        while (output_index < 3 && run_counts[output_index] != 0)
            output_index++;

        if (output_index == 3)
            return -1;

        input_a_index = (output_index + 1) % 3;
        input_b_index = (output_index + 2) % 3;

        pairs = run_counts[input_a_index] < run_counts[input_b_index]
              ? run_counts[input_a_index]
              : run_counts[input_b_index];

        if (pairs == 0)
            return -1;

        if (fseek(tapes[output_index].stream, 0, SEEK_SET) != 0)
            return -1;

        reader_a.stream = tapes[input_a_index].stream;
        reader_a.stats = stats;
        reader_a.remaining = 0;

        reader_b.stream = tapes[input_b_index].stream;
        reader_b.stats = stats;
        reader_b.remaining = 0;

        for (size_t i = 0; i < pairs; i++) {
            if (!merge_one_run(
                    &reader_a,
                    &reader_b,
                    tapes[output_index].stream,
                    stats,
                    &phase_values))
                return -1;
        }

        if (fflush(tapes[output_index].stream) != 0)
            return -1;

        if (fseek(tapes[output_index].stream, 0, SEEK_SET) != 0)
            return -1;

        run_counts[input_a_index] -= pairs;
        run_counts[input_b_index] -= pairs;
        run_counts[output_index] = pairs;

        stats->merge_passes++;
        if (getenv("POLYPHASE_TRACE") != NULL) {
            fprintf(stderr, "Phase %zu: %llu values\n",
                    stats->merge_passes, phase_values);
        }
    }

    for (int i = 0; i < 3; i++) {
        if (run_counts[i] == 1)
            return i;
    }

    return -1;
}
// Coordinate run creation, distribution, merging, and final output.
int polyphase_sort(
    const char *input_file,
    const char *output_file,
    size_t M,
    size_t K,
    const IOConfig *config,
    IOStats *stats
) {
    TapeStream input = {0};
    TapeStream run_spool = {0};
    TapeStream tapes[3] = {{0}};
    TapeStream output = {0};

    size_t run_counts[3] = {0};
    size_t runs_a = 0;
    size_t runs_b = 0;
    int final_tape = -1;
    bool ok = false;

    if (stats == NULL)
        return 0;

    *stats = (IOStats){0};

    if (input_file == NULL || output_file == NULL ||
        M == 0 || M > INT_MAX ||
        M > SIZE_MAX / sizeof(int) ||
        K != 2)
        return 0;

    if (!tape_stream_open(&input, input_file, "rb", config))
        goto cleanup;

    if (!tape_stream_open(&run_spool, NULL, NULL, config))
        goto cleanup;

    if (!create_initial_runs(&input, &run_spool, M, stats))
        goto cleanup;

    if (!tape_stream_close(&input))
        goto cleanup;

    if (stats->initial_runs > 0) {
        if (!find_tape_run_counts(
                stats->initial_runs,
                &runs_a,
                &runs_b))
            goto cleanup;

        for (size_t i = 0; i < 3; i++) {
            if (!tape_stream_open(&tapes[i], NULL, NULL, config))
                goto cleanup;
        }

        if (!distribute_runs(
                &run_spool,
                &tapes[0],
                &tapes[1],
                stats->initial_runs,
                stats,
                &runs_a,
                &runs_b))
            goto cleanup;

        run_counts[0] = runs_a;
        run_counts[1] = runs_b;

        final_tape = run_polyphase_phases(tapes, run_counts, stats);
        if (final_tape < 0)
            goto cleanup;

        stats->total_passes = 1 + stats->merge_passes;
    }

    if (!tape_stream_open(&output, output_file, "wb", config))
        goto cleanup;

    if (final_tape >= 0) {
        PolyphaseTapeReader reader;
        int value;
        int status;

        reader.stream = tapes[final_tape].stream;
        reader.stats = stats;
        reader.remaining = 0;

        if (polyphase_begin_run(&reader) != 1)
            goto cleanup;

        while ((status = polyphase_read_value(&reader, &value)) == 1) {
            if (!tape_write_int(output.stream, value, stats))
                goto cleanup;
        }

        if (status < 0)
            goto cleanup;
    }

    ok = true;

cleanup:
    if (!tape_stream_close(&output))
        ok = false;

    if (!tape_stream_close(&input))
        ok = false;

    if (!tape_stream_close(&run_spool))
        ok = false;

    for (size_t i = 0; i < 3; i++) {
        if (!tape_stream_close(&tapes[i]))
            ok = false;
    }

    return ok ? 1 : 0;
}
