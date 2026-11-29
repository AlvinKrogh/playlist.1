#include "singly_linked_list.h"

#include <assert.h>
#include <stdlib.h>

int main(void) {
  Node *head = nullptr;

  assert(delete_at(&head, 0) == nullptr);
  assert(delete_at(nullptr, 0) == nullptr);

  int first = 1;
  int second = 2;
  Node *second_node = malloc(sizeof(Node));
  Node *first_node = malloc(sizeof(Node));
  assert(first_node && second_node);
  *second_node = (Node){.data = &second, .next = nullptr};
  *first_node = (Node){.data = &first, .next = nullptr};
  assert(insert_at(&head, 0, first_node) == first_node);
  assert(insert_at(&head, 1, second_node) == second_node);

  assert(delete_at(&head, 2) == nullptr);
  assert(list_len(head) == 2);

  assert(delete_at(&head, 0) == &first);
  assert(head == second_node);
  assert(delete_at(&head, 0) == &second);
  assert(head == nullptr);
  assert(delete_at(&head, 0) == nullptr);

  Node songs[] = {
      {.data = "First", .next = &songs[1]},
      {.data = "Second", .next = &songs[2]},
      {.data = "Third", .next = &songs[3]},
      {.data = "Fourth", .next = nullptr},
  };
  head = &songs[0];

  assert(move_song(nullptr, 0, 0) == nullptr);
  assert(move_song(&head, 4, 0) == nullptr);
  assert(move_song(&head, 0, 4) == nullptr);
  assert(move_song(&head, 1, 1) == &songs[1]);
  assert(head == &songs[0] && songs[0].next == &songs[1]);

  assert(move_song(&head, 1, 3) == &songs[1]);
  assert(head == &songs[0]);
  assert(songs[0].next == &songs[2]);
  assert(songs[2].next == &songs[3]);
  assert(songs[3].next == &songs[1]);
  assert(songs[1].next == nullptr);

  assert(move_song(&head, 3, 0) == &songs[1]);
  assert(head == &songs[1]);
  assert(songs[1].next == &songs[0]);
  assert(songs[0].next == &songs[2]);
  assert(songs[2].next == &songs[3]);
  assert(songs[3].next == nullptr);

  assert(move_song(&head, 0, 3) == &songs[1]);
  assert(head == &songs[0]);
  assert(songs[0].next == &songs[2]);
  assert(songs[2].next == &songs[3]);
  assert(songs[3].next == &songs[1]);
  assert(list_len(head) == 4);

  return EXIT_SUCCESS;
}
