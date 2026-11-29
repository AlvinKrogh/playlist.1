#pragma once

#include <stdbool.h>
#include <stddef.h>

/**
 * Selects `sample_count` distinct word pointers uniformly without replacement.
 * The caller owns the returned array and must free it. Returns false for
 * invalid arguments or allocation failure.
 */
bool sample_words(const char *const words[], size_t word_count,
                  size_t sample_count, const char ***sample_out);
