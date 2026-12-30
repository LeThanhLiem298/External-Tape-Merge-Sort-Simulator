#include "../src/tape.h"

#include <stdio.h>

int main(void) {
    IOConfig config = {4};
    IOStats stats = {0};
    TapeStream tape = {0};
    int value;
    int ok = 1;

    if (!tape_stream_open(&tape, NULL, NULL, &config)) return 1;
    for (int i = 1; i <= 3; i++) {
        if (!tape_stream_write_int(&tape, i, &stats)) ok = 0;
    }
    if (stats.bytes_written != 6 || stats.blocks_written != 2) ok = 0;
    if (!tape_stream_rewind(&tape)) ok = 0;
    for (int i = 1; i <= 3; i++) {
        if (tape_stream_read_int(&tape, &value, &stats) != 1 || value != i)
            ok = 0;
    }
    if (tape_stream_read_int(&tape, &value, &stats) != 0 ||
        stats.bytes_read != 6 || stats.blocks_read != 2) ok = 0;
    if (!tape_stream_rewind(&tape) ||
        tape_stream_read_int(&tape, &value, &stats) != 1 ||
        stats.blocks_read != 3) ok = 0;
    if (!tape_stream_close(&tape)) ok = 0;

    printf("[%s] Stream block counting and rewind\n", ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}
