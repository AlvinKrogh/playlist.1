#include "word_sampling.h"

#include <stdint.h>
#include <stdlib.h>

bool sample_words(const char *const words[], size_t word_count,
                  size_t sample_count, const char ***sample_out) {
  if (!sample_out)
    return false;
  *sample_out = NULL;

  if (sample_count > word_count || (sample_count && !words) ||
      sample_count > SIZE_MAX / sizeof(**sample_out))
    return false;

  if (!sample_count)
    return true;

  const char **sample = malloc(sample_count * sizeof(*sample));
  if (!sample)
    return false;

  for (size_t i = 0; i < sample_count; ++i)
    sample[i] = words[i];

  for (size_t i = sample_count; i < word_count; ++i) {
    size_t selected = (size_t)rand() % (i + 1);
    if (selected < sample_count)
      sample[selected] = words[i];
  }

  *sample_out = sample;
  return true;
}
