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
    tape->page = (TapePageBuffer){0};
    tape_block_reset(&tape->read_counter, size);
    tape_block_reset(&tape->write_counter, size);

    tape->stream = path ? fopen(path, mode) : tmpfile();

    if (tape->stream == NULL)
        return false;

    if (size > 0) {
        // Some C runtimes reject a one-byte stdio buffer.
        size_t stdio_size = size < 2 ? 2 : size;
        tape->buffer = malloc(stdio_size);

        if (tape->buffer == NULL) {
            tape_stream_close(tape);
            return false;
        }

        if (setvbuf(tape->stream, tape->buffer,
                    _IOFBF, stdio_size) != 0) {
            tape_stream_close(tape);
            return false;
        }
    }

    if (size > 0) {
        tape->page.data = malloc(size);

        if (tape->page.data == NULL) {
            tape_stream_close(tape);
            return false;
        }

        tape->page.capacity = size;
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
    free(tape->page.data);

    tape->page = (TapePageBuffer){0};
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

// Count logical blocks touched by each stream, rather than OS disk requests.
int tape_stream_read_int(TapeStream *tape, int *value, IOStats *stats) {
    IOStats local = {0};
    IOStats *counts = stats != NULL ? stats : &local;
    unsigned long long before = counts->bytes_read;
    if (tape == NULL || tape->stream == NULL) return -1;
    int status = tape_read_int(tape->stream, value, counts);
    size_t bytes = (size_t)(counts->bytes_read - before);
    counts->blocks_read += tape_block_advance(&tape->read_counter, bytes);
    return status;
}

bool tape_stream_write_int(TapeStream *tape, int value, IOStats *stats) {
    IOStats local = {0};
    IOStats *counts = stats != NULL ? stats : &local;
    unsigned long long before = counts->bytes_written;
    if (tape == NULL || tape->stream == NULL) return false;
    bool ok = tape_write_int(tape->stream, value, counts);
    size_t bytes = (size_t)(counts->bytes_written - before);
    counts->blocks_written += tape_block_advance(&tape->write_counter, bytes);
    return ok;
}

// Rewind a tape before changing its role; a later pass counts its blocks again.
bool tape_stream_rewind(TapeStream *tape) {
    if (tape == NULL || tape->stream == NULL ||
        fseek(tape->stream, 0, SEEK_SET) != 0) return false;
    tape_block_reset(&tape->read_counter, tape->read_counter.block_size);
    tape_block_reset(&tape->write_counter, tape->write_counter.block_size);
    return true;
}

// Reset the logical block position.
void tape_block_reset(TapeBlockCounter *counter, size_t block_size) {
    if (counter == NULL) return;

    counter->block_size = block_size;
    counter->offset = 0;
    counter->last_block = 0;
    counter->has_last_block = false;
}

// Count logical blocks entered by a sequential byte span.
unsigned long long tape_block_advance(
    TapeBlockCounter *counter,
    size_t bytes
) {
    unsigned long long blocks = 0;
    size_t remaining = bytes;

    if (counter == NULL || counter->block_size == 0 || bytes == 0)
        return 0;

    while (remaining > 0) {
        size_t position =
            (size_t)(counter->offset % counter->block_size);
        size_t available = counter->block_size - position;
        size_t step = remaining < available ? remaining : available;

        unsigned long long block = counter->offset / counter->block_size;

        if (!counter->has_last_block || counter->last_block != block) {
            blocks++;
            counter->last_block = block;
            counter->has_last_block = true;
        }

        counter->offset += step;
        remaining -= step;
    }

    return blocks;
}

// Load one block from a seekable binary stream.
bool tape_page_load(
    TapeStream *tape,
    unsigned long long block_index,
    IOStats *stats
) {
    if (tape == NULL || tape->stream == NULL ||
        tape->page.data == NULL || tape->page.capacity == 0 ||
        tape->page.dirty)
        return false;

    if (block_index > (unsigned long long)LONG_MAX / tape->page.capacity)
        return false;

    long offset = (long)(block_index * tape->page.capacity);

    if (fseek(tape->stream, offset, SEEK_SET) != 0)
        return false;

    size_t count = fread(
        tape->page.data, 1, tape->page.capacity, tape->stream
    );

    if (ferror(tape->stream))
        return false;

    tape->page.block_index = block_index;
    tape->page.valid_bytes = count;
    tape->page.position = 0;
    tape->page.loaded = true;

    if (count > 0 && stats != NULL)
        stats->blocks_read++;

    return true;
}

// Write a modified page to a seekable binary stream.
bool tape_page_flush(TapeStream *tape, IOStats *stats) {
    if (tape == NULL || tape->stream == NULL ||
        tape->page.data == NULL || tape->page.capacity == 0)
        return false;

    if (!tape->page.dirty)
        return true;

    if (tape->page.valid_bytes > tape->page.capacity)
        return false;

    if (tape->page.block_index >
        (unsigned long long)LONG_MAX / tape->page.capacity)
        return false;

    long offset = (long)(
        tape->page.block_index * tape->page.capacity
    );

    if (fseek(tape->stream, offset, SEEK_SET) != 0)
        return false;

    size_t length = tape->page.valid_bytes;

    if (length > 0) {
        if (fwrite(tape->page.data, 1, length, tape->stream)
            != length)
            return false;

        if (fflush(tape->stream) != 0)
            return false;

        if (stats != NULL)
            stats->blocks_written++;
    }

    tape->page.dirty = false;
    tape->page.loaded = true;
    return true;
}

// Read one byte from the current page, loading the next page as needed.
// Returns 1 on success, 0 at end of file, and -1 on error.
int tape_page_read_byte(
    TapeStream *tape,
    unsigned char *value,
    IOStats *stats
) {
    if (tape == NULL || value == NULL ||
        tape->page.capacity == 0 || tape->page.dirty)
        return -1;

    if (!tape->page.loaded) {
        if (!tape_page_load(tape, 0, stats))
            return -1;
    }

    if (tape->page.position >= tape->page.valid_bytes) {
        if (tape->page.valid_bytes < tape->page.capacity)
            return 0;

        if (!tape_page_load(
                tape, tape->page.block_index + 1, stats))
            return -1;

        if (tape->page.valid_bytes == 0)
            return 0;
    }

    *value = tape->page.data[tape->page.position++];
    return 1;
}
