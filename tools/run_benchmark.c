#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "../src/benchmark.h"

static int parse_size_t(const char *text, size_t *out) {
    char *end = NULL;
    unsigned long long val;
    if (text == NULL || *text == '\0' || text[0] == '-') return 0;
    errno = 0;
    val = strtoull(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0') return 0;
    *out = (size_t)val;
    return 1;
}

static void print_usage(const char *prog) {
    fprintf(stderr,
            "Usage: %s <input_file> <kway_output> <polyphase_output> <M> <block_size> <csv_path>\n"
            "  Runs both K-way and Polyphase with K=2 on the same input.\n"
            "  block_size = 0 uses default C library buffering.\n",
            prog);
}

static void print_result(const BenchmarkResult *r) {
    printf("[%s] algo=%-9s N=%zu size=%lluB M=%zu K=%zu block=%zu | "
           "runs=%zu merge_passes=%zu poly_phases=%zu | "
           "read=%lluB write=%lluB blk_read=%llu blk_write=%llu | "
           "wall=%.3fms cpu=%.3fms\n",
           r->verified ? "PASS" : "FAIL",
           r->algorithm, r->N, r->file_size_bytes,
           r->M, r->K, r->block_size,
           r->initial_runs, r->merge_passes, r->polyphase_phases,
           r->bytes_read, r->bytes_written,
           r->blocks_read, r->blocks_written,
           r->wall_time_ms, r->cpu_time_ms);
}

int main(int argc, char **argv) {
    const char *input_file;
    const char *kway_output;
    const char *poly_output;
    const char *csv_path;
    const size_t K = 2;
    size_t M = 0, block_size = 0;
    IOConfig config;
    BenchmarkResult kway_res, poly_res;
    size_t kway_count = 0, poly_count = 0;

    if (argc != 7) {
        print_usage(argv[0]);
        return 2;
    }

    input_file = argv[1];
    kway_output = argv[2];
    poly_output = argv[3];
    csv_path = argv[6];

    if (!parse_size_t(argv[4], &M) || M == 0) {
        fprintf(stderr, "Error: M must be a positive integer.\n");
        return 2;
    }
    if (!parse_size_t(argv[5], &block_size)) {
        fprintf(stderr, "Error: block_size must be a non-negative integer.\n");
        return 2;
    }

    config.block_size = block_size;

    /* Run and verify K-way merge. */
    if (!benchmark_run_kway(input_file, kway_output, M, K, &config, &kway_res)) {
        fprintf(stderr, "Error: kway_sort failed.\n");
        return 1;
    }
    if (!benchmark_verify_sort(input_file, kway_output, &kway_count)) {
        fprintf(stderr, "Error: K-way output verification failed! CSV was not written.\n");
        return 1;
    }
    kway_res.N = kway_count;
    kway_res.verified = 1;

    /* Run and verify Polyphase merge. */
    if (!benchmark_run_polyphase(input_file, poly_output, M, K, &config, &poly_res)) {
        fprintf(stderr, "Error: polyphase_sort failed.\n");
        return 1;
    }
    if (!benchmark_verify_sort(input_file, poly_output, &poly_count)) {
        fprintf(stderr, "Error: Polyphase output verification failed! CSV was not written.\n");
        return 1;
    }
    poly_res.N = poly_count;
    poly_res.verified = 1;

    /* Append both rows only after both algorithms succeed and pass verification. */
    if (!benchmark_append_csv(csv_path, &kway_res)) return 1;
    if (!benchmark_append_csv(csv_path, &poly_res)) return 1;

    print_result(&kway_res);
    print_result(&poly_res);
    return 0;
}
