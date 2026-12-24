#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/kway_sort.h"
#include "../src/tape.h"

typedef struct {
    size_t N;
    size_t M;
    size_t K;
} PassTestConfig;

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static size_t predict_initial_runs(size_t N, size_t M) {
    if (N == 0 || M == 0) return 0;
    return N / M + (N % M != 0);
}

static size_t predict_merge_passes(size_t initial_runs, size_t K) {
    size_t passes = 0;
    size_t runs = initial_runs;
    if (K < 2) return 0;
    while (runs > 1) {
        runs = runs / K + (runs % K != 0);
        passes++;
    }
    return passes;
}

static int verify_output_matches_array(const char *output_path,
                                       const int *expected,
                                       size_t N) {
    FILE *fp = fopen(output_path, "r");
    IOStats ignored = {0};
    size_t i = 0;
    int ok = 1;

    if (fp == NULL) return 0;
    for (;;) {
        int val = 0;
        int status = tape_read_int(fp, &val, &ignored);
        if (status < 0) {
            ok = 0;
            break;
        }
        if (status == 0) break;
        if (i >= N || val != expected[i]) {
            ok = 0;
            break;
        }
        i++;
    }
    if (i != N) ok = 0;
    if (fclose(fp) != 0) ok = 0;
    return ok;
}

static int run_case(const PassTestConfig *cfg, FILE *csv, size_t case_idx) {
    char input_path[128];
    char output_path[128];
    int *data = NULL;
    FILE *in_fp = NULL;
    IOStats stats = {0};
    size_t expected_runs = predict_initial_runs(cfg->N, cfg->M);
    size_t expected_passes = predict_merge_passes(expected_runs, cfg->K);
    int sort_ok = 0;
    int output_ok = 0;
    int stats_ok = 0;
    int passed = 0;
    size_t i;

    snprintf(input_path, sizeof(input_path), "tmp_kway_pass_in_%zu.txt", case_idx);
    snprintf(output_path, sizeof(output_path), "tmp_kway_pass_out_%zu.txt", case_idx);

    if (cfg->N > 0) {
        data = (int *)malloc(cfg->N * sizeof(*data));
        if (data == NULL) {
            fprintf(stderr, "Error: out of memory for N=%zu\n", cfg->N);
            return 0;
        }
    }

    in_fp = fopen(input_path, "w");
    if (in_fp == NULL) {
        fprintf(stderr, "Error: cannot create '%s'\n", input_path);
        free(data);
        return 0;
    }

    srand((unsigned int)(42 + case_idx));
    for (i = 0; i < cfg->N; ++i) {
        int val = (cfg->N == 6) ? (int)((int[]){42, 17, 8, 33, 25, 10})[i]
                                : (rand() % 100000 - 50000);
        data[i] = val;
        if (fprintf(in_fp, "%d\n", val) < 0) {
            (void)fclose(in_fp);
            (void)remove(input_path);
            free(data);
            return 0;
        }
    }
    if (fclose(in_fp) != 0) {
        (void)remove(input_path);
        free(data);
        return 0;
    }

    if (cfg->N > 0) {
        qsort(data, cfg->N, sizeof(*data), compare_ints);
    }

    sort_ok = kway_sort(input_path, output_path, cfg->M, cfg->K, NULL, &stats);
    if (sort_ok) {
        output_ok = verify_output_matches_array(output_path, data, cfg->N);
        stats_ok = (stats.initial_runs == expected_runs &&
                    stats.merge_passes == expected_passes);
        passed = output_ok && stats_ok;
    }

    fprintf(csv, "%zu,%zu,%zu,%zu,%zu,%zu,%zu,%s\n",
            cfg->N, cfg->M, cfg->K,
            expected_runs, stats.initial_runs,
            expected_passes, stats.merge_passes,
            output_ok ? "PASS" : "FAIL");

    printf("[%s] N=%-4zu M=%-2zu K=%zu | runs: %zu (exp %zu) | passes: %zu (exp %zu) | output: %s\n",
           passed ? "PASS" : "FAIL",
           cfg->N, cfg->M, cfg->K,
           stats.initial_runs, expected_runs,
           stats.merge_passes, expected_passes,
           output_ok ? "OK" : "BAD");

    (void)remove(input_path);
    (void)remove(output_path);
    free(data);
    return passed;
}

int main(void) {
    static const PassTestConfig configs[] = {
        {6,    2,  2},
        {100,  10, 2},
        {100,  10, 3},
        {100,  10, 5},
        {1000, 50, 4},
        {5,    10, 2},
        {0,    10, 2}
    };
    const size_t total = sizeof(configs) / sizeof(configs[0]);
    const char *csv_path = "evidence/week-3/kway-pass-comparison.csv";
    FILE *csv = fopen(csv_path, "w");
    size_t passed = 0;
    size_t i;

    if (csv == NULL) {
        fprintf(stderr, "Error: cannot open '%s'. Make sure folder evidence/week-3 exists.\n",
                csv_path);
        return 1;
    }

    fprintf(csv, "N,M,K,expected_runs,actual_runs,expected_merge_passes,actual_merge_passes,output_check\n");

    for (i = 0; i < total; ++i) {
        if (run_case(&configs[i], csv, i)) passed++;
    }

    if (fclose(csv) != 0) {
        fprintf(stderr, "Error: failed to close '%s'.\n", csv_path);
        return 1;
    }

    printf("Summary: %zu/%zu passed. CSV saved to %s\n", passed, total, csv_path);
    return (passed == total) ? 0 : 1;
}
