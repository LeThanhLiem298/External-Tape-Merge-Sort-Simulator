#include "polyphase_tape.h"

int polyphase_begin_run(PolyphaseTapeReader *reader) {
    int length;
    int status;

    if (reader->remaining != 0) return -1;

    status = tape_stream_read_int(reader->stream, &length, reader->stats);
    if (status <= 0) return status;
    if (length < 0) return -1;

    reader->remaining = length;
    return 1;
}

int polyphase_read_value(PolyphaseTapeReader *reader, int *value) {
    if (reader->remaining == 0) return 0;

    if (tape_stream_read_int(reader->stream, value, reader->stats) != 1)
        return -1;

    reader->remaining--;
    return 1;
}

bool polyphase_write_run_header(TapeStream *stream, int length, IOStats *stats) {
    if (length < 0) return false;

    return tape_stream_write_int(stream, length, stats);
}