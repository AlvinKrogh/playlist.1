# Playlist

This C program loads tracks from `playlist.txt`, demonstrates playlist
operations, and writes the result to `playlist-out.txt`.

## Run the tests

With Clang installed, run:

```sh
./tests/run_tests.sh
```

If you use GCC, run `CC=gcc ./tests/run_tests.sh`.

The test script builds and runs the linked-list unit tests and exercises the
program with empty, short, and full playlist files.
