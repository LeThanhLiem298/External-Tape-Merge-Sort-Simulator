#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>

// Generate a repeatable sequence of pseudo-random numbers.
static uint32_t next_random(uint32_t *state) {
    uint32_t x = *state;

    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;

    *state = x;
    return x;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <output_file> <target_bytes>\n",
                argv[0]);
        return 1;
    }

    char *end;
    errno = 0;
    unsigned long long target = strtoull(argv[2], &end, 10);

    if (errno != 0 || *end != '\0' || target == 0 ||
        argv[2][0] == '-') {
        fprintf(stderr, "Invalid target size.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "wbx");
    if (file == NULL) {
        perror("Cannot create output file");
        return 1;
    }

    // Use a larger output buffer for faster writing.
    static char buffer[1024 * 1024];
    if (setvbuf(file, buffer, _IOFBF, sizeof(buffer)) != 0) {
        fprintf(stderr, "Cannot configure output buffer.\n");
        fclose(file);
        return 1;
    }

    uint32_t seed = 42;
    unsigned long long bytes_written = 0;
    unsigned long long count = 0;
    unsigned long long next_report = 100000000ULL;

    while (bytes_written < target) {
        int value = (int)(next_random(&seed) % 2000001U) - 1000000;
        char line[32];

        int length = snprintf(line, sizeof(line), "%d\n", value);

        if (length <= 0 || (size_t)length >= sizeof(line) ||
            fwrite(line, 1, (size_t)length, file) != (size_t)length) {
            fprintf(stderr, "Write error.\n");
            fclose(file);
            return 1;
        }

        bytes_written += (unsigned long long)length;
        count++;

        if (bytes_written >= next_report) {
            printf("Generated %.1f MB\n",
                   bytes_written / 1000000.0);
            next_report += 100000000ULL;
        }
    }

    if (fclose(file) != 0) {
        perror("Cannot finish output file");
        return 1;
    }

    printf("Dataset generated successfully.\n");
    printf("File: %s\n", argv[1]);
    printf("Records: %llu\n", count);
    printf("Size: %llu bytes\n", bytes_written);

    return 0;
}