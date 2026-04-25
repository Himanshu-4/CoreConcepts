#include "sll.h"
#include <stdio.h>
#include <stdlib.h>

sll_t *sll_init(void) {
  sll_t *l = malloc(sizeof(sll_t));
  if (!l)
    return NULL;
  l->head = NULL;
  l->len = 0;
  return l;
}

static sll_node_t *make_node(int data) {
  sll_node_t *n = malloc(sizeof(sll_node_t));
  if (!n)
    return NULL;
  n->data = data;
  n->next = NULL;
  return n;
}

int sll_push_front(sll_t *l, int data) {
  sll_node_t *n = make_node(data);
  if (!n)
    return -1;
  n->next = l->head;
  l->head = n;
  l->len++;
  return 0;
}

int sll_push_back(sll_t *l, int data) {
  sll_node_t *n = make_node(data);
  if (!n)
    return -1;
  if (!l->head) {
    l->head = n;
    l->len++;
    return 0;
  }
  sll_node_t *cur = l->head;
  while (cur->next)
    cur = cur->next;
  cur->next = n;
  l->len++;
  return 0;
}

int sll_pop_front(sll_t *l, int *out) {
  if (!l->head)
    return -1;
  sll_node_t *old = l->head;
  if (out)
    *out = old->data;
  l->head = old->next;
  free(old);
  l->len--;
  return 0;
}

int sll_remove(sll_t *l, int data) {
  sll_node_t **cur = &l->head;
  while (*cur) {
    if ((*cur)->data == data) {
      sll_node_t *del = *cur;
      *cur = del->next;
      free(del);
      l->len--;
      return 0;
    }
    cur = &(*cur)->next;
  }
  return -1;
}

int sll_search(const sll_t *l, int data) {
  int idx = 0;
  for (sll_node_t *c = l->head; c; c = c->next, idx++)
    if (c->data == data)
      return idx;
  return -1;
}

void sll_reverse(sll_t *l) {
  sll_node_t *prev = NULL, *cur = l->head, *next = NULL;
  while (cur) {
    next = cur->next;
    cur->next = prev;
    prev = cur;
    cur = next;
  }
  l->head = prev;
}

void sll_print(const sll_t *l) {
  for (sll_node_t *c = l->head; c; c = c->next)
    printf("%d -> ", c->data);
  printf("NULL\n");
}

void sll_free(sll_t *l) {
  sll_node_t *c = l->head;
  while (c) {
    sll_node_t *t = c->next;
    free(c);
    c = t;
  }
  free(l);
}

int main(void) {
  sll_t *l = sll_init();
  sll_push_back(l, 1);
  sll_push_back(l, 2);
  sll_push_back(l, 3);
  sll_push_front(l, 0);
  printf("List: ");
  sll_print(l);
  printf("Search 2 → idx %d\n", sll_search(l, 2));
  sll_remove(l, 2);
  printf("After remove 2: ");
  sll_print(l);
  sll_reverse(l);
  printf("Reversed: ");
  sll_print(l);
  sll_free(l);
  return 0;
}
