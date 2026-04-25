#include <stdio.h>
#include <stdlib.h>

typedef struct cll_node {
  int data;
  struct cll_node *next;
} cll_node_t;
typedef struct {
  cll_node_t *tail;
  size_t len;
} cll_t; /* tail->next = head */

cll_t *cll_init(void) {
  cll_t *l = calloc(1, sizeof(cll_t));
  return l;
}

int cll_push_front(cll_t *l, int d) {
  cll_node_t *n = malloc(sizeof(cll_node_t));
  if (!n)
    return -1;
  n->data = d;
  if (!l->tail) {
    n->next = n;
    l->tail = n;
  } else {
    n->next = l->tail->next;
    l->tail->next = n;
  }
  l->len++;
  return 0;
}
int cll_push_back(cll_t *l, int d) {
  if (cll_push_front(l, d) < 0)
    return -1;
  l->tail = l->tail->next; /* new node is now tail */
  return 0;
}
int cll_pop_front(cll_t *l, int *out) {
  if (!l->tail)
    return -1;
  cll_node_t *head = l->tail->next;
  if (out)
    *out = head->data;
  if (head == l->tail)
    l->tail = NULL;
  else
    l->tail->next = head->next;
  free(head);
  l->len--;
  return 0;
}
void cll_print(const cll_t *l) {
  if (!l->tail) {
    printf("(empty)\n");
    return;
  }
  cll_node_t *cur = l->tail->next; /* head */
  do {
    printf("%d -> ", cur->data);
    cur = cur->next;
  } while (cur != l->tail->next);
  printf("(head)\n");
}
void cll_free(cll_t *l) {
  while (l->len)
    cll_pop_front(l, NULL);
  free(l);
}

int main(void) {
  cll_t *l = cll_init();
  cll_push_back(l, 1);
  cll_push_back(l, 2);
  cll_push_back(l, 3);
  cll_push_front(l, 0);
  printf("CLL: ");
  cll_print(l);
  int v;
  cll_pop_front(l, &v);
  printf("pop → %d: ");
  cll_print(l);
  cll_free(l);
  return 0;
}
