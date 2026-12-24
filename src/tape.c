#include "tape.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

// Open a file or temporary stream with optional buffering.
bool tape_stream_open(TapeStream *tape, const char *path,
                      const char *mode, const IOConfig *config) {
    size_t size = config ? config->block_size : 0;

    if (tape == NULL || (path != NULL && mode == NULL))
        return false;

    tape->stream = NULL;
    tape->buffer = NULL;

    tape->stream = path ? fopen(path, mode) : tmpfile();

    if (tape->stream == NULL)
        return false;

    if (size > 0) {
        tape->buffer = malloc(size);

        if (tape->buffer == NULL) {
            tape_stream_close(tape);
            return false;
        }

        if (setvbuf(tape->stream, tape->buffer,
                    _IOFBF, size) != 0) {
            tape_stream_close(tape);
            return false;
        }
    }

    return true;
}

// Close the stream and release its buffer.
bool tape_stream_close(TapeStream *tape) {
    bool ok = true;

    if (tape == NULL)
        return false;

    if (tape->stream != NULL) {
        if (fclose(tape->stream) != 0)
            ok = false;
    }

    free(tape->buffer);

    tape->stream = NULL;
    tape->buffer = NULL;

    return ok;
}

// Read and validate an integer, counting logical bytes read.
int tape_read_int(FILE *stream, int *value, IOStats *stats) {
    int c;
    char token[TOKEN_BUFFER_SIZE];
    size_t length = 0;
    bool too_long = false;
    bool contains_nul = false;
    char *end = NULL;
    long parsed;

    if (stream == NULL || value == NULL) return -1;
    if (ferror(stream)) {
        fprintf(stderr, "Error: failed while reading a data file.\n");
        return -1;
    }
    // The previous token may already have consumed EOF; avoid probing again.
    if (feof(stream)) return 0;

    do {
        c = fgetc(stream);
        if (c != EOF && stats != NULL) stats->bytes_read++;
    } while (c != EOF && isspace((unsigned char)c));

    if (c == EOF) {
        if (ferror(stream)) {
            fprintf(stderr, "Error: failed while reading a data file.\n");
            return -1;
        }
        return 0;
    }

    while (c != EOF && !isspace((unsigned char)c)) {
        if (c == '\0') {
            contains_nul = true;
        } else if (length + 1 < sizeof(token)) {
            token[length++] = (char)c;
        } else {
            too_long = true;
        }
        c = fgetc(stream);
        if (c != EOF && stats != NULL) stats->bytes_read++;
    }
    if (c == EOF && ferror(stream)) {
        fprintf(stderr, "Error: failed while reading a data file.\n");
        return -1;
    }
    token[length] = '\0';

    if (contains_nul) {
        fprintf(stderr, "Error: integer token contains a NUL byte.\n");
        return -1;
    }
    if (too_long) {
        fprintf(stderr, "Error: integer token is too long.\n");
        return -1;
    }
    errno = 0;
    parsed = strtol(token, &end, 10);
    if (errno == ERANGE || end == token || *end != '\0' ||
        parsed < INT_MIN || parsed > INT_MAX) {
        fprintf(stderr, "Error: invalid integer token '%s'.\n", token);
        return -1;
    }

    *value = (int)parsed;
    return 1;
}

// Write an integer and count the logical bytes written.
bool tape_write_int(FILE *stream, int value, IOStats *stats) {
    char line[64];
    int length = snprintf(line, sizeof(line), "%d\n", value);
    if (length < 0 || (size_t)length >= sizeof(line)) return false;
    if (fputs(line, stream) == EOF) return false;
    if (stats != NULL) stats->bytes_written += (unsigned long long)length;
    return true;
}
