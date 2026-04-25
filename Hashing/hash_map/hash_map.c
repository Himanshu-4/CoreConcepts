// Hash map: string key → int value, open-addressing with FNV-1a hash
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HM_CAP 64
#define HM_EMPTY NULL

typedef struct {
  char *key;
  int val;
  bool occupied;
} hm_entry_t;

typedef struct {
  hm_entry_t entries[HM_CAP];
  size_t count;
} hash_map_t;

static size_t fnv1a(const char *s) {
  size_t h = 2166136261u;
  while (*s) {
    h ^= (unsigned char)*s++;
    h *= 16777619u;
  }
  return h % HM_CAP;
}

void hm_init(hash_map_t *m) { memset(m, 0, sizeof(*m)); }

int hm_set(hash_map_t *m, const char *key, int val) {
  size_t i = fnv1a(key), start = i;
  do {
    if (!m->entries[i].occupied || strcmp(m->entries[i].key, key) == 0) {
      if (!m->entries[i].occupied) {
        m->entries[i].key = strdup(key);
        if (!m->entries[i].key)
          return -1;
        m->count++;
      }
      m->entries[i].val = val;
      m->entries[i].occupied = true;
      return 0;
    }
    i = (i + 1) % HM_CAP;
  } while (i != start);
  return -1; /* full */
}

bool hm_get(const hash_map_t *m, const char *key, int *out) {
  size_t i = fnv1a(key), start = i;
  do {
    if (!m->entries[i].occupied)
      return false;
    if (strcmp(m->entries[i].key, key) == 0) {
      if (out)
        *out = m->entries[i].val;
      return true;
    }
    i = (i + 1) % HM_CAP;
  } while (i != start);
  return false;
}

void hm_destroy(hash_map_t *m) {
  for (int i = 0; i < HM_CAP; i++)
    if (m->entries[i].occupied)
      free(m->entries[i].key);
}

int main(void) {
  hash_map_t m;
  hm_init(&m);
  hm_set(&m, "alpha", 1);
  hm_set(&m, "beta", 2);
  hm_set(&m, "gamma", 3);
  hm_set(&m, "alpha", 99); /* update */

  int v;
  printf("alpha → %d\n", hm_get(&m, "alpha", &v) ? v : -1);
  printf("beta  → %d\n", hm_get(&m, "beta", &v) ? v : -1);
  printf("delta → %s\n", hm_get(&m, "delta", &v) ? "found" : "not found");
  hm_destroy(&m);
  return 0;
}
