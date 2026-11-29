#include "singly_linked_list.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

constexpr size_t TRACK_TITLE_SIZE = 60;

#define PLAYLIST_IN_PATH "playlist.txt"
#define PLAYLIST_OUT_PATH "playlist-out.txt"
// To avoid unnecessary complexity, we fix the filenames instead of getting them
// through runtime parameters.

typedef char Track[TRACK_TITLE_SIZE];
Node *playlist;

static void append_track(Node **list, const char *title, size_t length) {
  Node *new_node = malloc(sizeof(*new_node));
  Track *data = malloc(sizeof(*data));
  if (!new_node || !data) {
    free(new_node);
    free(data);
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  memcpy(data, title, length);
  (*data)[length] = '\0';
  new_node->data = data;
  new_node->next = nullptr;

  if (!insert_at(list, list_len(*list), new_node)) {
    free(data);
    free(new_node);
    fprintf(stderr, "Could not append track to playlist\n");
    exit(EXIT_FAILURE);
  }
}

/// Reads tracks separated by `delimiter` or a newline and inserts them to `list`.
Node **load_file(const char *filename, Node **list, char delimiter) {
  auto f = fopen(filename, "r");
  if (!f) {
    perror(filename);
    exit(EXIT_FAILURE);
  }
  char title[TRACK_TITLE_SIZE];
  size_t length = 0;
  int ch;

  while ((ch = fgetc(f)) != EOF) {
    if (ch == delimiter || ch == '\n') {
      append_track(list, title, length);
      length = 0;
      continue;
    }

    if (length >= sizeof(title) - 1) {
      fprintf(stderr, "Track title exceeds %zu characters in %s\n",
              sizeof(title) - 1, filename);
      fclose(f);
      exit(EXIT_FAILURE);
    }

    title[length++] = (char)ch;
  }

  if (ferror(f)) {
    perror(filename);
    fclose(f);
    exit(EXIT_FAILURE);
  }
  if (length)
    append_track(list, title, length);

  fclose(f);
  return list;
}

/// Saves `list` contents separated by `delimiter` to `filename`.
void save_file(const char *filename, Node *list, char delimiter) {
  auto f = fopen(filename, "w");
  if (!f) {
    perror(filename);
    exit(EXIT_FAILURE);
  }

  Node *current = list;
  int has_track = 0;
  while (current) {
    if (has_track && fputc(delimiter, f) == EOF) {
      perror(filename);
      fclose(f);
      exit(EXIT_FAILURE);
    }
    if (fputs((char *)current->data, f) == EOF) {
      perror(filename);
      fclose(f);
      exit(EXIT_FAILURE);
    }
    has_track = 1;
    current = current->next;
  }

  if (has_track && fputc('\n', f) == EOF) {
    perror(filename);
    fclose(f);
    exit(EXIT_FAILURE);
  }

  if (fclose(f) == EOF) {
    perror(filename);
    exit(EXIT_FAILURE);
  }
}

void print_tracks(const Node *const playlist) {
  auto current = playlist;
  for (size_t i = 1; current; i++, current = current->next)
    printf("%2zu: %s\n", i, (char *)current->data);
}

int main(int argc, char **argv) {
  char delimiter = '\n';
  if (argc != 1) {
    if (argc != 3 || strcmp(argv[1], "-d") != 0 ||
        argv[2][0] == '\0' || argv[2][1] != '\0' ||
        argv[2][0] == '\n' || argv[2][0] == '\r') {
      fprintf(stderr, "Usage: %s [-d single-character-delimiter]\n", argv[0]);
      return EXIT_FAILURE;
    }
    delimiter = argv[2][0];
  }

  load_file(PLAYLIST_IN_PATH, &playlist, delimiter);
  puts("Loaded tracks:");
  print_tracks(playlist);

  // Delete the fifth track when it exists.
  const size_t node_index_to_del = 4;
  if (node_index_to_del < list_len(playlist))
    free(delete_at(&playlist, node_index_to_del));

  // Insert the example track at position 3, or append when the list is shorter.
  Node node = {.data = "Tarkan – Şımarık 💋", .next = nullptr};
  const size_t insert_index = list_len(playlist) < 3 ? list_len(playlist) : 3;
  insert_at(&playlist, insert_index, &node);

  save_file(PLAYLIST_OUT_PATH, playlist, delimiter);
  return EXIT_SUCCESS;
}