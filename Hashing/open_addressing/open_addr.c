// Open-addressing hash table — linear probing demonstration
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define OA_CAP 16

typedef struct {
  int key;
  int val;
  bool occupied;
  bool deleted;
} oa_slot_t;

typedef struct {
  oa_slot_t slots[OA_CAP];
  size_t count;
} oa_table_t;

static int hash(int k) { return (int)((unsigned)k * 2654435761u % OA_CAP); }

void oa_init(oa_table_t *t) { memset(t, 0, sizeof(*t)); }

int oa_insert(oa_table_t *t, int k, int v) {
  int i = hash(k), start = i;
  do {
    if (!t->slots[i].occupied) {
      t->slots[i] = (oa_slot_t){k, v, true, false};
      t->count++;
      return 0;
    }
    if (t->slots[i].key == k) {
      t->slots[i].val = v;
      return 0;
    }
    i = (i + 1) % OA_CAP;
  } while (i != start);
  return -1;
}
bool oa_get(const oa_table_t *t, int k, int *out) {
  int i = hash(k), start = i;
  do {
    if (!t->slots[i].occupied && !t->slots[i].deleted)
      return false;
    if (t->slots[i].occupied && t->slots[i].key == k) {
      if (out)
        *out = t->slots[i].val;
      return true;
    }
    i = (i + 1) % OA_CAP;
  } while (i != start);
  return false;
}
bool oa_remove(oa_table_t *t, int k) {
  int i = hash(k), start = i;
  do {
    if (!t->slots[i].occupied && !t->slots[i].deleted)
      return false;
    if (t->slots[i].occupied && t->slots[i].key == k) {
      t->slots[i].occupied = false;
      t->slots[i].deleted = true;
      t->count--;
      return true;
    }
    i = (i + 1) % OA_CAP;
  } while (i != start);
  return false;
}

int main(void) {
  oa_table_t t;
  oa_init(&t);
  oa_insert(&t, 1, 100);
  oa_insert(&t, 17, 200); /* 1 and 17 hash to same slot with cap=16 */
  oa_insert(&t, 3, 300);
  int v;
  printf("get(1)  → %d\n", oa_get(&t, 1, &v) ? v : -1);
  printf("get(17) → %d\n", oa_get(&t, 17, &v) ? v : -1);
  oa_remove(&t, 1);
  printf("get(17) after remove(1) → %d\n", oa_get(&t, 17, &v) ? v : -1);
  return 0;
}
