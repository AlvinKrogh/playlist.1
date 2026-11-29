#include "word_sampling.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static const char *WORDS[] = {"cat", "jumps", "red", "quickly", "moon"};

int main(int argc, char **argv) {
  size_t sample_count = 3;
  if (argc > 2) {
    fprintf(stderr, "Usage: %s [number-of-words]\n", argv[0]);
    return EXIT_FAILURE;
  }
  if (argc == 2) {
    char *end;
    errno = 0;
    unsigned long long parsed = strtoull(argv[1], &end, 10);
    if (errno || end == argv[1] || *end != '\0' ||
        parsed > sizeof(WORDS) / sizeof(WORDS[0])) {
      fprintf(stderr, "Choose a number from 0 to %zu\n",
              sizeof(WORDS) / sizeof(WORDS[0]));
      return EXIT_FAILURE;
    }
    sample_count = (size_t)parsed;
  }

  srand((unsigned)time(NULL));

  const char **sample;
  if (!sample_words(WORDS, sizeof(WORDS) / sizeof(WORDS[0]), sample_count,
                    &sample)) {
    perror("Could not select words");
    return EXIT_FAILURE;
  }

  puts("Selected words:");
  for (size_t i = 0; i < sample_count; ++i)
    puts(sample[i]);

  free(sample);
  return EXIT_SUCCESS;
}
