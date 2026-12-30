#ifndef TAPE_H
#define TAPE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define TOKEN_BUFFER_SIZE 128

// Save I/O buffer size
typedef struct {
    size_t block_size;
} IOConfig;

typedef struct {
    size_t block_size;
    unsigned long long offset;
    unsigned long long last_block;
    bool has_last_block;
} TapeBlockCounter;

typedef struct {
    unsigned char *data;
    size_t capacity;
    size_t valid_bytes;
    size_t position;
    unsigned long long block_index;
    bool dirty;
    bool loaded;
} TapePageBuffer;

// Maintain open files and file buffer memory areas
typedef struct {
    FILE *stream;
    char *buffer;
    TapePageBuffer page;
    TapeBlockCounter read_counter;
    TapeBlockCounter write_counter;
} TapeStream;

bool tape_stream_open(TapeStream *tape, const char *path, const char *mode, const IOConfig *config);

bool tape_stream_close(TapeStream *tape);
typedef struct {
    unsigned long long bytes_read;
    unsigned long long bytes_written;
    size_t initial_runs;
    size_t merge_passes;
    size_t total_passes;
    unsigned long long blocks_read;
    unsigned long long blocks_written;
} IOStats;

bool tape_page_load(
    TapeStream *tape,
    unsigned long long block_index,
    IOStats *stats
);

bool tape_page_flush(TapeStream *tape, IOStats *stats);

int tape_page_read_byte(
    TapeStream *tape,
    unsigned char *value,
    IOStats *stats
);

/* Returns 1 for a value, 0 at end of input, or -1 on error. */
int tape_read_int(FILE *stream, int *value, IOStats *stats);

/* Returns true if the value was written successfully. */
bool tape_write_int(FILE *stream, int value, IOStats *stats);

// Stream wrappers count logical block accesses independently per stream.
int tape_stream_read_int(TapeStream *tape, int *value, IOStats *stats);
bool tape_stream_write_int(TapeStream *tape, int value, IOStats *stats);
bool tape_stream_rewind(TapeStream *tape);

void tape_block_reset(TapeBlockCounter *counter, size_t block_size);

unsigned long long tape_block_advance(
    TapeBlockCounter *counter,
    size_t bytes
);

#endif
