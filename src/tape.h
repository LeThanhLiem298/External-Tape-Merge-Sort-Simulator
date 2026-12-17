#ifndef TAPE_H
#define TAPE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define TOKEN_BUFFER_SIZE 128

typedef struct {
    unsigned long long bytes_read;
    unsigned long long bytes_written;
    size_t initial_runs;
    size_t merge_passes;
    size_t total_passes;
} IOStats;

/* Returns 1 for a value, 0 at end of input, or -1 on error. */
int tape_read_int(FILE *stream, int *value, IOStats *stats);

/* Returns true if the value was written successfully. */
bool tape_write_int(FILE *stream, int value, IOStats *stats);

#endif