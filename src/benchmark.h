#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <stddef.h>
#include "tape.h"

typedef struct {
    const char *algorithm;
    size_t N;
    unsigned long long file_size_bytes;
    size_t M;
    size_t K;
    size_t block_size;
    size_t initial_runs;
    size_t merge_passes;       /* Used by K-way merge */
    size_t polyphase_phases;   /* Used by Polyphase merge (0 for K-way) */
    unsigned long long bytes_read;
    unsigned long long bytes_written;
    unsigned long long blocks_read;
    unsigned long long blocks_written;
    double wall_time_ms;
    double cpu_time_ms;
    int verified;              /* 1 if output is valid, 0 otherwise */
} BenchmarkResult;

/* Get the actual file size on disk in bytes using OS metadata (no full file read).
 * Returns 1 on success, 0 on failure. */
int benchmark_get_file_size(const char *path, unsigned long long *size_out);

/* Verify input/output files by checking record count, multiset digest (sum & xor),
 * and verifying that output is in non-decreasing order. Returns 1 if valid, 0 otherwise. */
int benchmark_verify_sort(const char *input_path,
                          const char *output_path,
                          size_t *out_record_count);

/* Measure execution time of kway_sort() only (excluding data generation and verification).
 * Returns 1 on success, 0 on failure. */
int benchmark_run_kway(const char *input_file,
                       const char *output_file,
                       size_t M,
                       size_t K,
                       const IOConfig *config,
                       BenchmarkResult *result);

/* Measure execution time of polyphase_sort() only (excluding data generation and verification).
 * Returns 1 on success, 0 on failure. */
int benchmark_run_polyphase(const char *input_file,
                            const char *output_file,
                            size_t M,
                            size_t K,
                            const IOConfig *config,
                            BenchmarkResult *result);

/* Append one benchmark row to the CSV file (writes header automatically if empty/new).
 * Returns 1 on success, 0 on failure. */
int benchmark_append_csv(const char *csv_path, const BenchmarkResult *result);

#endif
