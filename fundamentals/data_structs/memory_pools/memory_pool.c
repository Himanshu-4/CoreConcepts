#include "memory_pool.h"
#include <stdio.h>
#include <string.h>

void pool_init(mem_pool_t *p) {
  memset(p->used, 0, sizeof(p->used));
  p->free_count = POOL_BLOCK_COUNT;
}

void *pool_alloc(mem_pool_t *p) {
  for (size_t i = 0; i < POOL_BLOCK_COUNT; i++) {
    if (!p->used[i]) {
      p->used[i] = true;
      p->free_count--;
      return p->storage[i];
    }
  }
  fprintf(stderr, "pool_alloc: out of blocks\n");
  return NULL;
}

int pool_free(mem_pool_t *p, void *ptr) {
  for (size_t i = 0; i < POOL_BLOCK_COUNT; i++) {
    if ((void *)p->storage[i] == ptr) {
      if (!p->used[i]) {
        fprintf(stderr, "pool_free: double free\n");
        return -1;
      }
      memset(p->storage[i], 0, POOL_BLOCK_SIZE);
      p->used[i] = false;
      p->free_count++;
      return 0;
    }
  }
  fprintf(stderr, "pool_free: pointer not from this pool\n");
  return -1;
}

int main(void) {
  mem_pool_t pool;
  pool_init(&pool);
  printf("free blocks: %zu\n", pool.free_count);

  void *a = pool_alloc(&pool);
  void *b = pool_alloc(&pool);
  printf("after 2 allocs, free: %zu\n", pool.free_count);

  pool_free(&pool, a);
  printf("after 1 free, free: %zu\n", pool.free_count);

  void *c = pool_alloc(&pool);
  (void)b;
  (void)c;
  printf("after re-alloc, free: %zu\n", pool.free_count);
  return 0;
}
