#ifndef KWAY_SORT_H
#define KWAY_SORT_H

#include "tape.h"

/* Returns 1 on success, 0 on failure.
 * Temporarily uses const void *config until IOConfig is added to tape.h.
 */
int kway_sort(const char *input_file, const char *output_file,
              size_t M, size_t K, const void *config, IOStats *stats);

#endif
