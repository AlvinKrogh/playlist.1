#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char **argv) {
  uint64_t rolls = UINT64_C(1000000);
  if (argc > 2) {
    fprintf(stderr, "Usage: %s [number-of-rolls]\n", argv[0]);
    return EXIT_FAILURE;
  }
  if (argc == 2) {
    char *end;
    errno = 0;
    unsigned long long parsed = strtoull(argv[1], &end, 10);
    if (errno || end == argv[1] || *end != '\0' || parsed == 0) {
      fprintf(stderr, "The number of rolls must be a positive integer\n");
      return EXIT_FAILURE;
    }
    rolls = (uint64_t)parsed;
  }

  uint64_t counts[13] = {0};
  srand((unsigned)time(NULL));
  for (uint64_t i = 0; i < rolls; ++i) {
    unsigned first = (unsigned)(rand() % 6) + 1;
    unsigned second = (unsigned)(rand() % 6) + 1;
    ++counts[first + second];
  }

  puts("sum,count,percentage");
  for (unsigned sum = 2; sum <= 12; ++sum) {
    double percentage = (double)counts[sum] * 100.0 / (double)rolls;
    printf("%u,%" PRIu64 ",%.2f\n", sum, counts[sum], percentage);
  }
  return EXIT_SUCCESS;
}
