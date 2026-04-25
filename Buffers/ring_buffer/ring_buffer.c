// Ring Buffer (circular buffer) — power-of-two size, lock-free SPSC friendly
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define RB_SIZE 8u /* must be power of 2 */
#define RB_MASK (RB_SIZE - 1u)

typedef struct {
  uint8_t buf[RB_SIZE];
  uint32_t head; /* consumer */
  uint32_t tail; /* producer */
} ring_buf_t;

void rb_init(ring_buf_t *rb) { rb->head = rb->tail = 0; }
bool rb_empty(const ring_buf_t *rb) { return rb->head == rb->tail; }
bool rb_full(const ring_buf_t *rb) { return (rb->tail - rb->head) == RB_SIZE; }
size_t rb_count(const ring_buf_t *rb) { return rb->tail - rb->head; }

bool rb_push(ring_buf_t *rb, uint8_t byte) {
  if (rb_full(rb))
    return false;
  rb->buf[rb->tail++ & RB_MASK] = byte;
  return true;
}
bool rb_pop(ring_buf_t *rb, uint8_t *out) {
  if (rb_empty(rb))
    return false;
  if (out)
    *out = rb->buf[rb->head++ & RB_MASK];
  return true;
}
size_t rb_write(ring_buf_t *rb, const uint8_t *data, size_t len) {
  size_t n = 0;
  while (n < len && rb_push(rb, data[n]))
    n++;
  return n;
}
size_t rb_read(ring_buf_t *rb, uint8_t *data, size_t len) {
  size_t n = 0;
  while (n < len && rb_pop(rb, &data[n]))
    n++;
  return n;
}

int main(void) {
  ring_buf_t rb;
  rb_init(&rb);
  const uint8_t msg[] = {1, 2, 3, 4, 5};
  rb_write(&rb, msg, 5);
  printf("count: %zu\n", rb_count(&rb));
  uint8_t out[8];
  size_t n = rb_read(&rb, out, 8);
  printf("read %zu bytes: ", n);
  for (size_t i = 0; i < n; i++)
    printf("%d ", out[i]);
  printf("\n");
  printf("empty: %d\n", rb_empty(&rb));
  return 0;
}
