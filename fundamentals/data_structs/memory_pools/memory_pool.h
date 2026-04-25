#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include <stdbool.h>
#include <stddef.h>

#define POOL_BLOCK_SIZE 32u
#define POOL_BLOCK_COUNT 16u

typedef struct {
  unsigned char storage[POOL_BLOCK_COUNT][POOL_BLOCK_SIZE];
  bool used[POOL_BLOCK_COUNT];
  size_t free_count;
} mem_pool_t;

void pool_init(mem_pool_t *p);
void *pool_alloc(mem_pool_t *p);
int pool_free(mem_pool_t *p, void *ptr);

#endif
