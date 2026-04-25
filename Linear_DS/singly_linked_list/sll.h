#ifndef SLL_H
#define SLL_H
#include <stddef.h>
typedef struct sll_node {
  int data;
  struct sll_node *next;
} sll_node_t;
typedef struct {
  sll_node_t *head;
  size_t len;
} sll_t;

sll_t *sll_init(void);
int sll_push_front(sll_t *l, int data);
int sll_push_back(sll_t *l, int data);
int sll_pop_front(sll_t *l, int *out);
int sll_remove(sll_t *l, int data);
int sll_search(const sll_t *l, int data);
void sll_reverse(sll_t *l);
void sll_print(const sll_t *l);
void sll_free(sll_t *l);
#endif
