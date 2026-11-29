# Playlist

This C program loads tracks from `playlist.txt`, demonstrates playlist
operations, and writes the result to `playlist-out.txt`. By default, each
track is separated by a newline.

To use a different single-character separator for the playlist file, pass it
with `-d`. For example, `./playlist -d ','` reads comma- or newline-separated
tracks and writes them separated by commas. Newlines are accepted as input
separators in either mode. Track titles may contain up to 59 characters and
cannot contain the selected separator because escaping is not supported.

The linked-list API also provides `move_song(&playlist, from, to)` to reorder a
track. Both positions are zero-based; for example, `move_song(&playlist, 2, 1)`
moves the third track up one position. Invalid positions leave the playlist
unchanged.

## Run the tests

With Clang installed, run:

```sh
./tests/run_tests.sh
```

If you use GCC, run `CC=gcc ./tests/run_tests.sh`.

The test script builds and runs the linked-list unit tests and exercises the
program with empty, short, and full playlist files, including alternate
separators. The unit tests also cover moving songs in both directions and
rejecting invalid positions.

## Additional C exercises

`shuffling_words` demonstrates reservoir sampling: it selects a requested
number of distinct words from the source array without copying the entire
array. It uses O(n) additional memory for a sample of n words and accepts an
optional sample count (default 3):

```sh
clang -std=gnu23 -Iinclude src/shuffling_words.c src/word_sampling.c -o shuffling_words
./shuffling_words 3
```

`two_dice_statistics` simulates two six-sided dice and prints the count and
percentage for each possible sum. It defaults to one million rolls; pass a
positive integer to choose another number:

```sh
clang -std=gnu23 src/two_dice_statistics.c -o two_dice_statistics
./two_dice_statistics 1000000
```

Both programs are included in `./tests/run_tests.sh`.
