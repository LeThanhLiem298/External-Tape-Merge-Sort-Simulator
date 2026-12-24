#include "../src/tape.h"

#include <stdio.h>

int main(void) {
    const size_t sizes[] = {
        4096, 16384, 65536, 262144
    };

    int failures = 0;

    for (size_t i = 0; i < 4; i++) {
        IOConfig config = {sizes[i]};
        TapeStream tape = {0};
        IOStats stats = {0};
        int value = 0;
        int ok = 1;

        if (!tape_stream_open(&tape, NULL, NULL, &config)) {
            printf("[FAIL] Open buffer %zu\n", sizes[i]);
            failures++;
            continue;
        }

        if (!tape_write_int(tape.stream, 42, &stats))
            ok = 0;

        if (fflush(tape.stream) != 0)
            ok = 0;

        if (fseek(tape.stream, 0, SEEK_SET) != 0)
            ok = 0;

        if (ok && tape_read_int(tape.stream, &value, &stats) != 1)
            ok = 0;

        if (value != 42)
            ok = 0;

        if (stats.bytes_read != 3 ||
            stats.bytes_written != 3)
            ok = 0;

        if (!tape_stream_close(&tape))
            ok = 0;

        printf("[%s] Buffer %zu bytes\n",
               ok ? "PASS" : "FAIL", sizes[i]);

        if (!ok)
            failures++;
    }

    return failures ? 1 : 0;
}