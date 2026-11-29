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

  return EXIT_SUCCESS;
}
