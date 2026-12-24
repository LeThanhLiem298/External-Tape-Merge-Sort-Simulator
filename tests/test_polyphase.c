#include "../src/polyphase_sort.h"

#include <stdio.h>
#include <stdlib.h>

static const char *input_path = "polyphase_test_input.tmp";
static const char *output_path = "polyphase_test_output.tmp";

static bool write_input(const int *values, size_t count) {
    FILE *file = fopen(input_path, "wb");

    if (file == NULL)
        return false;

    for (size_t i = 0; i < count; i++) {
        if (fprintf(file, "%d\n", values[i]) < 0) {
            fclose(file);
            return false;
        }
    }

    return fclose(file) == 0;
}

static bool output_matches(const int *expected, size_t count) {
    FILE *file = fopen(output_path, "rb");

    if (file == NULL)
        return false;

    for (size_t i = 0; i < count; i++) {
        int value;

        if (fscanf(file, "%d", &value) != 1 || value != expected[i]) {
            fclose(file);
            return false;
        }
    }

    int extra;
    bool ok = fscanf(file, "%d", &extra) == EOF && !ferror(file);

    if (fclose(file) != 0)
        ok = false;

    return ok;
}

static bool run_case(
    const char *name,
    const int *input,
    size_t input_count,
    const int *expected,
    size_t expected_count,
    size_t M,
    size_t expected_runs,
    size_t expected_merge_phases
) {
    IOConfig config = {4096};
    IOStats stats = {0};

    bool ok = write_input(input, input_count);

    if (ok) {
        ok = polyphase_sort(
            input_path,
            output_path,
            M,
            2,
            &config,
            &stats
        ) == 1;
    }

    if (ok)
        ok = output_matches(expected, expected_count);

    if (ok)
        ok = stats.initial_runs == expected_runs &&
             stats.merge_passes == expected_merge_phases;

    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);

    if (ok && input_count == 6 && M == 2) {
        printf("  Initial runs: %zu\n", stats.initial_runs);
        printf("  Merge phases: %zu\n", stats.merge_passes);
        printf("  Total passes: %zu\n", stats.total_passes);
    }

    return ok;
}

int main(void) {
    const int hand_input[] = {42, 17, 8, 33, 25, 10};
    const int hand_expected[] = {8, 10, 17, 25, 33, 42};

    const int single_input[] = {42};
    const int single_expected[] = {42};

    const int duplicate_input[] = {3, 3, 1, 3, 1, 2, 2};
    const int duplicate_expected[] = {1, 1, 2, 2, 3, 3, 3};

    int passed = 0;
    int total = 3;

    if (run_case(
            "Week 1 hand trace",
            hand_input, 6,
            hand_expected, 6,
            2, 3, 2))
        passed++;

    if (run_case(
            "single value",
            single_input, 1,
            single_expected, 1,
            2, 1, 0))
        passed++;

    if (run_case(
            "duplicate values",
            duplicate_input, 7,
            duplicate_expected, 7,
            3, 3, 2))
        passed++;
    
    const int multi_input[] = {8, 7, 6, 5, 4, 3, 2, 1};
    const int multi_expected[] = {1, 2, 3, 4, 5, 6, 7, 8};

    total++;

    if (run_case(
        "Fibonacci distribution with dummy run",
        multi_input, 8,
        multi_expected, 8,
        2, 4, 3))
    passed++;

    if (write_input(NULL, 0)) {
        IOConfig config = {4096};
        IOStats stats = {0};
        bool empty_ok =
            polyphase_sort(input_path, output_path, 2, 2, &config, &stats) == 1 &&
            output_matches(NULL, 0) &&
            stats.initial_runs == 0 &&
            stats.merge_passes == 0;

        total++;

        printf("[%s] empty input\n", empty_ok ? "PASS" : "FAIL");

        if (empty_ok)
            passed++;
    } else {
        total++;
        printf("[FAIL] prepare empty input\n");
    }
    // Test invalid input
    IOConfig config = {4096};
    IOStats stats = {0};

    FILE *bad_file = fopen(input_path, "wb");
    bool invalid_input_ok = false;

    if (bad_file != NULL) {
        bool written = fputs("42 invalid 17\n", bad_file) != EOF;
        bool closed = fclose(bad_file) == 0;

        if (written && closed) {
        invalid_input_ok =
            polyphase_sort(input_path, output_path,
                           2, 2, &config, &stats) == 0;
        }
    }

total++;
printf("[%s] invalid input rejected\n",
       invalid_input_ok ? "PASS" : "FAIL");

if (invalid_input_ok)
    passed++;

// Test unsupported merge order
bool invalid_k_ok =
    polyphase_sort(input_path, output_path,
                   2, 3, &config, &stats) == 0;

total++;
printf("[%s] invalid K rejected\n",
       invalid_k_ok ? "PASS" : "FAIL");

if (invalid_k_ok) {
    passed++;
}

const int large_input[] = {
    12, 11, 10, 9, 8, 7,
    6, 5, 4, 3, 2, 1
};

const int large_expected[] = {
    1, 2, 3, 4, 5, 6,
    7, 8, 9, 10, 11, 12
};

total++;

if (run_case(
        "Multiple Polyphase rotations",
        large_input, 12,
        large_expected, 12,
        2, 6, 4)) {
    passed++;
}

    {
        const size_t sizes[] = {4096, 16384, 65536, 262144};

        for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++) {
            IOConfig buffer_config = {sizes[i]};
            IOStats buffer_stats = {0};
            bool ok = write_input(hand_input, 6);

            if (ok) {
                ok = polyphase_sort(input_path, output_path, 2, 2,
                                    &buffer_config, &buffer_stats) == 1;
            }
            if (ok)
                ok = output_matches(hand_expected, 6);
            if (ok)
                ok = buffer_stats.initial_runs == 3 &&
                     buffer_stats.merge_passes == 2;

            total++;
            if (ok)
                passed++;
            printf("[%s] Polyphase buffer %zu bytes\n",
                   ok ? "PASS" : "FAIL", sizes[i]);
        }
    }

remove(input_path);
remove(output_path);

printf("Polyphase summary: %d/%d passed.\n", passed, total);
return passed == total ? 0 : 1;
}
