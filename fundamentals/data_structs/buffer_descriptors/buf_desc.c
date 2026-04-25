#include "buf_desc.h"
#include <stdio.h>
#include <string.h>

void bufpool_init(buf_pool_t *bp) {
  for (size_t i = 0; i < BUF_POOL_SIZE; i++) {
    bp->bufs[i].state = BUF_FREE;
    bp->bufs[i].len = 0;
    bp->bufs[i].tag = 0;
  }
  bp->free_count = BUF_POOL_SIZE;
}

buf_desc_t *bufpool_acquire(buf_pool_t *bp) {
  for (size_t i = 0; i < BUF_POOL_SIZE; i++) {
    if (bp->bufs[i].state == BUF_FREE) {
      bp->bufs[i].state = BUF_IN_USE;
      bp->free_count--;
      return &bp->bufs[i];
    }
  }
  return NULL;
}

int bufpool_release(buf_pool_t *bp, buf_desc_t *bd) {
  if (bd < bp->bufs || bd >= bp->bufs + BUF_POOL_SIZE)
    return -1;
  memset(bd->data, 0, sizeof(bd->data));
  bd->len = 0;
  bd->tag = 0;
  bd->state = BUF_FREE;
  bp->free_count++;
  return 0;
}

int main(void) {
  buf_pool_t bp;
  bufpool_init(&bp);
  printf("free descriptors: %zu\n", bp.free_count);

  buf_desc_t *bd1 = bufpool_acquire(&bp);
  buf_desc_t *bd2 = bufpool_acquire(&bp);
  const char *msg = "hello embedded";
  memcpy(bd1->data, msg, strlen(msg));
  bd1->len = strlen(msg);
  bd1->tag = 0x0001;
  bd1->state = BUF_READY;

  printf("free after 2 acquires: %zu\n", bp.free_count);
  printf("bd1 data: '%.*s' tag=%u\n", (int)bd1->len, bd1->data, bd1->tag);

  bufpool_release(&bp, bd1);
  bufpool_release(&bp, bd2);
  printf("free after 2 releases: %zu\n", bp.free_count);
  return 0;
}
