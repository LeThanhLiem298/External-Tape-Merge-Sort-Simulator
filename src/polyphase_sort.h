#ifndef POLYPHASE_SORT_H
#define POLYPHASE_SORT_H

#include "tape.h"

// Sort a file using two-way Polyphase merge. Returns 1 on success, 0 on failure.
int polyphase_sort(
    const char *input_file,
    const char *output_file,
    size_t M,
    size_t K,
    const IOConfig *config,
    IOStats *stats
);

#endif
