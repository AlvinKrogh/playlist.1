#include "word_sampling.h"

#include <assert.h>
#include <stdlib.h>

int main(void) {
  const char *words[] = {"cat", "jumps", "red", "quickly", "moon"};
  const size_t word_count = sizeof(words) / sizeof(words[0]);
  const char **sample = NULL;

  srand(1234);
  assert(sample_words(words, word_count, 3, &sample));
  for (size_t i = 0; i < 3; ++i) {
    int found = 0;
    for (size_t j = 0; j < word_count; ++j)
      found |= sample[i] == words[j];
    assert(found);
    for (size_t j = 0; j < i; ++j)
      assert(sample[i] != sample[j]);
  }
  free(sample);

  sample = NULL;
  assert(sample_words(words, word_count, 0, &sample));
  assert(sample == NULL);
  assert(!sample_words(words, word_count, word_count + 1, &sample));
  assert(sample == NULL);
  assert(!sample_words(NULL, 1, 1, &sample));
  assert(sample == NULL);
  assert(!sample_words(words, word_count, 1, NULL));

  return EXIT_SUCCESS;
}
