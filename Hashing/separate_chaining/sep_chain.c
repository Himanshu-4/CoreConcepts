// Separate chaining hash table
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define SC_BUCKETS 16

typedef struct sc_node {
  int key;
  int val;
  struct sc_node *next;
} sc_node_t;
typedef struct {
  sc_node_t *buckets[SC_BUCKETS];
  size_t count;
} sc_table_t;

static int hash(int k) { return (int)((unsigned)k * 2654435761u % SC_BUCKETS); }

void sc_init(sc_table_t *t) {
  for (int i = 0; i < SC_BUCKETS; i++)
    t->buckets[i] = NULL;
  t->count = 0;
}

int sc_insert(sc_table_t *t, int k, int v) {
  int h = hash(k);
  for (sc_node_t *n = t->buckets[h]; n; n = n->next) {
    if (n->key == k) {
      n->val = v;
      return 0;
    }
  }
  sc_node_t *n = malloc(sizeof(sc_node_t));
  if (!n)
    return -1;
  n->key = k;
  n->val = v;
  n->next = t->buckets[h];
  t->buckets[h] = n;
  t->count++;
  return 0;
}
bool sc_get(const sc_table_t *t, int k, int *out) {
  for (sc_node_t *n = t->buckets[hash(k)]; n; n = n->next)
    if (n->key == k) {
      if (out)
        *out = n->val;
      return true;
    }
  return false;
}
bool sc_remove(sc_table_t *t, int k) {
  int h = hash(k);
  sc_node_t **cur = &t->buckets[h];
  while (*cur) {
    if ((*cur)->key == k) {
      sc_node_t *del = *cur;
      *cur = del->next;
      free(del);
      t->count--;
      return true;
    }
    cur = &(*cur)->next;
  }
  return false;
}
void sc_destroy(sc_table_t *t) {
  for (int i = 0; i < SC_BUCKETS; i++) {
    sc_node_t *c = t->buckets[i];
    while (c) {
      sc_node_t *nx = c->next;
      free(c);
      c = nx;
    }
    t->buckets[i] = NULL;
  }
}

int main(void) {
  sc_table_t t;
  sc_init(&t);
  sc_insert(&t, 1, 100);
  sc_insert(&t, 17, 200);
  sc_insert(&t, 3, 300);
  sc_insert(&t, 1, 999); /* update */
  int v;
  printf("get(1)  → %d\n", sc_get(&t, 1, &v) ? v : -1);
  printf("get(17) → %d\n", sc_get(&t, 17, &v) ? v : -1);
  sc_remove(&t, 17);
  printf("get(17) after remove → %s\n",
         sc_get(&t, 17, &v) ? "found" : "not found");
  sc_destroy(&t);
  return 0;
}
