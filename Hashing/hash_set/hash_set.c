// Integer hash set — open-addressing with linear probing
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define HS_CAP 64
#define HS_EMPTY INT_MIN
#define HS_DELETED (INT_MIN + 1)
#include <limits.h>

typedef struct {
  int slots[HS_CAP];
  size_t count;
} hash_set_t;

static int hash(int v) { return (int)((unsigned)v * 2654435761u % HS_CAP); }

void hs_init(hash_set_t *s) {
  for (int i = 0; i < HS_CAP; i++)
    s->slots[i] = HS_EMPTY;
  s->count = 0;
}
bool hs_insert(hash_set_t *s, int v) {
  int i = hash(v), start = i;
  do {
    if (s->slots[i] == HS_EMPTY || s->slots[i] == HS_DELETED) {
      s->slots[i] = v;
      s->count++;
      return true;
    }
    if (s->slots[i] == v)
      return false; /* already exists */
    i = (i + 1) % HS_CAP;
  } while (i != start);
  return false;
}
bool hs_contains(const hash_set_t *s, int v) {
  int i = hash(v), start = i;
  do {
    if (s->slots[i] == HS_EMPTY)
      return false;
    if (s->slots[i] == v)
      return true;
    i = (i + 1) % HS_CAP;
  } while (i != start);
  return false;
}
bool hs_remove(hash_set_t *s, int v) {
  int i = hash(v), start = i;
  do {
    if (s->slots[i] == HS_EMPTY)
      return false;
    if (s->slots[i] == v) {
      s->slots[i] = HS_DELETED;
      s->count--;
      return true;
    }
    i = (i + 1) % HS_CAP;
  } while (i != start);
  return false;
}

int main(void) {
  hash_set_t s;
  hs_init(&s);
  hs_insert(&s, 5);
  hs_insert(&s, 10);
  hs_insert(&s, 15);
  printf("contains 10: %d\n", hs_contains(&s, 10));
  printf("contains 7:  %d\n", hs_contains(&s, 7));
  hs_remove(&s, 10);
  printf("after remove 10, contains 10: %d\n", hs_contains(&s, 10));
  printf("count: %zu\n", s.count);
  return 0;
}
