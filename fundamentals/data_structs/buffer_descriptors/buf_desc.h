#ifndef BUF_DESC_H
#define BUF_DESC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BUF_DATA_MAX 64u

typedef enum { BUF_FREE, BUF_IN_USE, BUF_READY } buf_state_t;

typedef struct {
  uint8_t data[BUF_DATA_MAX];
  size_t len;
  buf_state_t state;
  uint16_t tag;
} buf_desc_t;

#define BUF_POOL_SIZE 8u

typedef struct {
  buf_desc_t bufs[BUF_POOL_SIZE];
  size_t free_count;
} buf_pool_t;

void bufpool_init(buf_pool_t *bp);
buf_desc_t *bufpool_acquire(buf_pool_t *bp);
int bufpool_release(buf_pool_t *bp, buf_desc_t *bd);

#endif
