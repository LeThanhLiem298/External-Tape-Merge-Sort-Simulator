#ifndef KWAY_SORT_H
#define KWAY_SORT_H

#include "tape.h"

/*
 * Classical K-way External Merge Sort.
 * - M: maximum number of integers held in RAM buffer when creating initial runs.
 * - K: maximum number of runs merged at a time (K >= 2).
 * - config: optional I/O buffer configuration (NULL or block_size == 0 uses default C buffering).
 * - stats: output statistics (logical bytes, runs, passes).
 *
 * Returns 1 on success, 0 on failure.
 */
int kway_sort(const char *input_file, const char *output_file,
              size_t M, size_t K, const IOConfig *config, IOStats *stats);

#endif
