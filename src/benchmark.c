#include "benchmark.h"
#include "kway_sort.h"
#include "polyphase_sort.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/stat.h>
#endif

static double process_cpu_ms(void) {
#ifdef _WIN32
    FILETIME creation, exit_time, kernel, user;
    ULARGE_INTEGER kernel_time, user_time;

    if (!GetProcessTimes(GetCurrentProcess(), &creation, &exit_time,
                         &kernel, &user)) {
        return -1.0;
    }

    kernel_time.LowPart = kernel.dwLowDateTime;
    kernel_time.HighPart = kernel.dwHighDateTime;
    user_time.LowPart = user.dwLowDateTime;
    user_time.HighPart = user.dwHighDateTime;
    return ((double)kernel_time.QuadPart + (double)user_time.QuadPart) / 10000.0;
#else
    clock_t now = clock();
    if (now == (clock_t)-1) return -1.0;
    return (double)now * 1000.0 / CLOCKS_PER_SEC;
#endif
}

static double monotonic_ms(void) {
#ifdef _WIN32
    static LARGE_INTEGER freq = {0};
    LARGE_INTEGER counter;
    if (freq.QuadPart == 0) {
        if (!QueryPerformanceFrequency(&freq) || freq.QuadPart == 0) {
            return -1.0;
        }
    }
    if (!QueryPerformanceCounter(&counter)) {
        return -1.0;
    }
    return ((double)counter.QuadPart * 1000.0) / (double)freq.QuadPart;
#elif defined(CLOCK_MONOTONIC)
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        return -1.0;
    }
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1000000.0;
#else
    return -1.0;
#endif
}

int benchmark_get_file_size(const char *path, unsigned long long *size_out) {
    if (path == NULL || size_out == NULL) return 0;
    *size_out = 0;

#ifdef _WIN32
    {
        WIN32_FILE_ATTRIBUTE_DATA data;
        ULARGE_INTEGER size;
        if (!GetFileAttributesExA(path, GetFileExInfoStandard, &data)) {
            return 0;
        }
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            return 0;
        }
        size.LowPart = data.nFileSizeLow;
        size.HighPart = data.nFileSizeHigh;
        *size_out = (unsigned long long)size.QuadPart;
        return 1;
    }
#else
    {
        struct stat st;
        if (stat(path, &st) != 0) return 0;
        if (!S_ISREG(st.st_mode)) return 0;
        *size_out = (unsigned long long)st.st_size;
        return 1;
    }
#endif
}

static int scan_file_digest(const char *path,
                            int check_sorted,
                            size_t *count_out,
                            unsigned long long *sum_out,
                            unsigned long long *xor_out) {
    FILE *fp;
    IOStats ignored = {0};
    size_t count = 0;
    unsigned long long sum = 0;
    unsigned long long x = 0;
    int has_prev = 0;
    int prev = 0;
    int ok = 1;

    fp = fopen(path, "r");
    if (fp == NULL) return 0;

    for (;;) {
        int val = 0;
        int status = tape_read_int(fp, &val, &ignored);
        if (status < 0) {
            ok = 0;
            break;
        }
        if (status == 0) break;

        if (check_sorted && has_prev && val < prev) {
            ok = 0;
            break;
        }
        prev = val;
        has_prev = 1;
        count++;
        sum += (unsigned long long)(unsigned int)val;
        x ^= (unsigned long long)(unsigned int)val + 0x9e3779b97f4a7c15ULL;
    }

    if (fclose(fp) != 0) ok = 0;
    if (ok) {
        *count_out = count;
        *sum_out = sum;
        *xor_out = x;
    }
    return ok;
}

int benchmark_verify_sort(const char *input_path,
                          const char *output_path,
                          size_t *out_record_count) {
    size_t in_count = 0, out_count = 0;
    unsigned long long in_sum = 0, out_sum = 0;
    unsigned long long in_xor = 0, out_xor = 0;

    if (input_path == NULL || output_path == NULL) return 0;

    if (!scan_file_digest(input_path, 0, &in_count, &in_sum, &in_xor)) {
        return 0;
    }
    if (!scan_file_digest(output_path, 1, &out_count, &out_sum, &out_xor)) {
        return 0;
    }
    if (in_count != out_count || in_sum != out_sum || in_xor != out_xor) {
        return 0;
    }

    if (out_record_count != NULL) {
        *out_record_count = out_count;
    }
    return 1;
}

static int benchmark_run_algorithm(const char *algorithm_name,
                                   int (*sort_fn)(const char *, const char *,
                                                  size_t, size_t,
                                                  const IOConfig *, IOStats *),
                                   int is_polyphase,
                                   const char *input_file,
                                   const char *output_file,
                                   size_t M,
                                   size_t K,
                                   const IOConfig *config,
                                   BenchmarkResult *result) {
    IOStats stats;
    double wall_start, wall_end;
    double cpu_start, cpu_end;
    int sort_ok;

    if (input_file == NULL || output_file == NULL || result == NULL || sort_fn == NULL) {
        return 0;
    }
    memset(result, 0, sizeof(*result));
    memset(&stats, 0, sizeof(stats));

    result->algorithm = algorithm_name;
    result->M = M;
    result->K = K;
    result->block_size = (config != NULL) ? config->block_size : 0;

    (void)benchmark_get_file_size(input_file, &result->file_size_bytes);

    wall_start = monotonic_ms();
    cpu_start = process_cpu_ms();

    sort_ok = sort_fn(input_file, output_file, M, K, config, &stats);

    cpu_end = process_cpu_ms();
    wall_end = monotonic_ms();

    if (!sort_ok) return 0;

    result->initial_runs = stats.initial_runs;
    if (is_polyphase) {
        result->merge_passes = 0;
        result->polyphase_phases = stats.merge_passes;
    } else {
        result->merge_passes = stats.merge_passes;
        result->polyphase_phases = 0;
    }
    result->bytes_read = stats.bytes_read;
    result->bytes_written = stats.bytes_written;
    result->blocks_read = stats.blocks_read;
    result->blocks_written = stats.blocks_written;
    result->wall_time_ms = (wall_start >= 0.0 && wall_end >= 0.0)
                               ? (wall_end - wall_start)
                               : -1.0;
    result->cpu_time_ms = (cpu_start >= 0.0 && cpu_end >= cpu_start)
                              ? (cpu_end - cpu_start)
                              : -1.0;
    return 1;
}

int benchmark_run_kway(const char *input_file,
                       const char *output_file,
                       size_t M,
                       size_t K,
                       const IOConfig *config,
                       BenchmarkResult *result) {
    return benchmark_run_algorithm("kway", kway_sort, 0,
                                   input_file, output_file, M, K, config, result);
}

int benchmark_run_polyphase(const char *input_file,
                            const char *output_file,
                            size_t M,
                            size_t K,
                            const IOConfig *config,
                            BenchmarkResult *result) {
    return benchmark_run_algorithm("polyphase", polyphase_sort, 1,
                                   input_file, output_file, M, K, config, result);
}

int benchmark_append_csv(const char *csv_path, const BenchmarkResult *r) {
    FILE *check;
    FILE *csv;
    int need_header = 1;

    if (csv_path == NULL || r == NULL) return 0;

    check = fopen(csv_path, "rb");
    if (check != NULL) {
        int first = fgetc(check);
        if (first != EOF) need_header = 0;
        (void)fclose(check);
    }

    csv = fopen(csv_path, "a");
    if (csv == NULL) {
        fprintf(stderr, "Error: cannot open CSV file '%s'.\n", csv_path);
        return 0;
    }

    if (need_header) {
        fprintf(csv,
                "algorithm,N,file_size_bytes,M,K,block_size,"
                "initial_runs,merge_passes,polyphase_phases,"
                "bytes_read,bytes_written,blocks_read,blocks_written,"
                "wall_time_ms,cpu_time_ms,verified\n");
    }

    fprintf(csv,
            "%s,%zu,%llu,%zu,%zu,%zu,%zu,%zu,%zu,%llu,%llu,%llu,%llu,%.3f,%.3f,%s\n",
            r->algorithm ? r->algorithm : "unknown",
            r->N,
            r->file_size_bytes,
            r->M,
            r->K,
            r->block_size,
            r->initial_runs,
            r->merge_passes,
            r->polyphase_phases,
            r->bytes_read,
            r->bytes_written,
            r->blocks_read,
            r->blocks_written,
            r->wall_time_ms,
            r->cpu_time_ms,
            r->verified ? "PASS" : "FAIL");

    if (fclose(csv) != 0) return 0;
    return 1;
}
