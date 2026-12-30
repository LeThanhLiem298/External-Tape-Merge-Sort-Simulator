#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Simulate one-minute temperature readings in tenths of a degree Celsius.
// Each station contributes one 365-day year before the next station starts.
#define MINUTES_PER_DAY 1440U
#define MINUTES_PER_YEAR (365U * MINUTES_PER_DAY)

static uint32_t next_random(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

// A triangular cycle in [-amplitude, amplitude].
static int cycle(unsigned int position, unsigned int period, int amplitude) {
    unsigned int half = period / 2;
    unsigned int distance = position < half ? position : period - position;
    return -amplitude + (int)(2U * (unsigned int)amplitude * distance / half);
}

// Write a small signed integer and LF without per-record printf formatting.
static size_t format_reading(char *line, int value) {
    char reversed[12];
    size_t digits = 0;
    size_t length = 0;
    unsigned int magnitude;
    if (value < 0) {
        line[length++] = '-';
        magnitude = (unsigned int)(-(value + 1)) + 1U;
    } else {
        magnitude = (unsigned int)value;
    }
    do {
        reversed[digits++] = (char)('0' + magnitude % 10U);
        magnitude /= 10U;
    } while (magnitude != 0);
    while (digits > 0) line[length++] = reversed[--digits];
    line[length++] = '\n';
    return length;
}

int main(int argc, char **argv) {
    unsigned long long target, bytes = 0, records = 0, anomalies = 0;
    unsigned long long next_report = 100000000ULL;
    uint32_t random_state = 42U;
    unsigned int minute = 0, station = 0;
    int noise = 0;
    char *end;
    static char buffer[1024 * 1024];
    FILE *output;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <new-output-file> <target-bytes>\n", argv[0]);
        return 1;
    }
    errno = 0;
    target = strtoull(argv[2], &end, 10);
    if (argv[2][0] < '0' || argv[2][0] > '9' || *end != '\0' ||
        errno != 0 || target == 0 || target > ULLONG_MAX - 16ULL) {
        fprintf(stderr, "Invalid target size.\n");
        return 1;
    }
    // Exclusive creation protects existing datasets.
    output = fopen(argv[1], "wbx");
    if (output == NULL) {
        perror("Cannot create output file");
        return 1;
    }
    if (setvbuf(output, buffer, _IOFBF, sizeof(buffer)) != 0) {
        fprintf(stderr, "Cannot configure output buffer.\n");
        fclose(output);
        return 1;
    }

    while (bytes < target) {
        unsigned int day = minute / MINUTES_PER_DAY;
        unsigned int time_of_day = minute % MINUTES_PER_DAY;
        int station_base = 120 + (int)((station * 37U) % 241U) - 120;
        int seasonal = cycle(day, 365U, 75);
        int daily = cycle(time_of_day, MINUTES_PER_DAY, 45);
        int value;
        char line[16];
        size_t length;

        // Correlated noise changes gradually between adjacent measurements.
        noise = (noise * 7) / 8 + (int)(next_random(&random_state) % 5U) - 2;
        value = station_base + seasonal + daily + noise;
        // Rare sensor spikes, roughly one per 10,000 readings.
        if (next_random(&random_state) % 10000U == 0U) {
            value += (next_random(&random_state) & 1U) ? 120 : -120;
            anomalies++;
        }
        length = format_reading(line, value);
        if (fwrite(line, 1, length, output) != length) {
            fprintf(stderr, "Write failed; output may be incomplete.\n");
            fclose(output);
            return 1;
        }
        bytes += length;
        records++;
        minute++;
        if (minute == MINUTES_PER_YEAR) {
            minute = 0;
            station++;
            noise = 0;
        }
        if (bytes >= next_report) {
            printf("Generated %.1f MB\n", bytes / 1000000.0);
            fflush(stdout);
            if (next_report <= ULLONG_MAX - 100000000ULL)
                next_report += 100000000ULL;
        }
    }
    if (fclose(output) != 0) {
        perror("Cannot finish output file");
        return 1;
    }
    printf("Simulated temperature dataset generated.\n");
    printf("File: %s\nRecords: %llu\nSize: %llu bytes\n", argv[1], records, bytes);
    printf("Injected anomalies: %llu\n", anomalies);
    printf("Unit: 0.1 C; seed: 42; interval: 1 minute per station.\n");
    return 0;
}
