#ifndef LIBTMJ_ALLOC
#define LIBTMJ_ALLOC

#include <stdlib.h>

/**
 * @file
 *
 * Allocation helpers for sizes that are taken from the input, and so may be
 * zero (an empty JSON array, or an empty string of encoded data).
 *
 * The C standard allows malloc(0) and calloc(0, n) to return NULL. Since NULL
 * is how libtmj detects an allocation failure, on such a platform valid empty
 * input would be reported as the system being out of memory. These helpers
 * always request at least one byte/element, so that NULL only ever means
 * failure.
 *
 * @return On success, returns a pointer to allocated memory which needs to be
 * released with a call to free(), as with malloc(). On an out-of-memory
 * condition, returns NULL.
 */

static inline void* malloc_nonzero(size_t size) {
    return malloc(size > 0 ? size : 1);
}

static inline void* calloc_nonzero(size_t count, size_t size) {
    return calloc(count > 0 ? count : 1, size);
}

#endif
