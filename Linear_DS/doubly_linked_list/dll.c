#include <stdio.h>
#include <stdlib.h>

typedef struct dll_node {
  int data;
  struct dll_node *prev;
  struct dll_node *next;
} dll_node_t;

typedef struct {
  dll_node_t *head;
  dll_node_t *tail;
  size_t len;
} dll_t;

static dll_node_t *make_node(int d) {
  dll_node_t *n = malloc(sizeof(dll_node_t));
  if (!n)
    return NULL;
  n->data = d;
  n->prev = n->next = NULL;
  return n;
}

dll_t *dll_init(void) {
  dll_t *l = calloc(1, sizeof(dll_t));
  return l;
}
size_t dll_size(dll_t *l) { return l->len; }

int dll_push_front(dll_t *l, int d) {
  dll_node_t *n = make_node(d);
  if (!n)
    return -1;
  n->next = l->head;
  if (l->head)
    l->head->prev = n;
  l->head = n;
  if (!l->tail)
    l->tail = n;
  l->len++;
  return 0;
}
int dll_push_back(dll_t *l, int d) {
  dll_node_t *n = make_node(d);
  if (!n)
    return -1;
  n->prev = l->tail;
  if (l->tail)
    l->tail->next = n;
  l->tail = n;
  if (!l->head)
    l->head = n;
  l->len++;
  return 0;
}
int dll_pop_front(dll_t *l, int *out) {
  if (!l->head)
    return -1;
  dll_node_t *old = l->head;
  if (out)
    *out = old->data;
  l->head = old->next;
  if (l->head)
    l->head->prev = NULL;
  else
    l->tail = NULL;
  free(old);
  l->len--;
  return 0;
}
int dll_pop_back(dll_t *l, int *out) {
  if (!l->tail)
    return -1;
  dll_node_t *old = l->tail;
  if (out)
    *out = old->data;
  l->tail = old->prev;
  if (l->tail)
    l->tail->next = NULL;
  else
    l->head = NULL;
  free(old);
  l->len--;
  return 0;
}
void dll_print_forward(dll_t *l) {
  for (dll_node_t *c = l->head; c; c = c->next)
    printf("%d <-> ", c->data);
  printf("NULL\n");
}
void dll_print_backward(dll_t *l) {
  for (dll_node_t *c = l->tail; c; c = c->prev)
    printf("%d <-> ", c->data);
  printf("NULL\n");
}
void dll_free(dll_t *l) {
  dll_node_t *c = l->head;
  while (c) {
    dll_node_t *t = c->next;
    free(c);
    c = t;
  }
  free(l);
}

int main(void) {
  dll_t *l = dll_init();
  dll_push_back(l, 1);
  dll_push_back(l, 2);
  dll_push_back(l, 3);
  dll_push_front(l, 0);
  printf("Forward:  ");
  dll_print_forward(l);
  printf("Backward: ");
  dll_print_backward(l);
  int v;
  dll_pop_front(l, &v);
  printf("pop_front → %d: ", v);
  dll_print_forward(l);
  dll_pop_back(l, &v);
  printf("pop_back  → %d: ", v);
  dll_print_forward(l);
  dll_free(l);
  return 0;
}
