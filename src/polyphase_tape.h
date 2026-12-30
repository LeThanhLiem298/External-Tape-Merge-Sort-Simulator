#ifndef POLYPHASE_TAPE_H
#define POLYPHASE_TAPE_H

#include "tape.h"

typedef struct {
    TapeStream *stream;
    IOStats *stats;
    int remaining;
} PolyphaseTapeReader;

/* Returns 1 for a run header, 0 at end of tape, or -1 on error. */
int polyphase_begin_run(PolyphaseTapeReader *reader);

/* Returns 1 for a value, 0 at end of run, or -1 on error. */
int polyphase_read_value(PolyphaseTapeReader *reader, int *value);

/* Writes the number of values that will follow in this run. */
bool polyphase_write_run_header(TapeStream *stream, int length, IOStats *stats);

#endif