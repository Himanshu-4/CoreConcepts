// Conceptual lock-free SPSC (single-producer single-consumer) queue
// Uses acquire/release memory ordering — safe on any CPU with a memory model.
// Source: https://www.kernel.org/doc/html/latest/core-api/circular-buffers.html
#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define LFQUEUE_SIZE 8 /* must be power of 2 */
#define LFQUEUE_MASK (LFQUEUE_SIZE - 1)

typedef struct {
  int data[LFQUEUE_SIZE];
  atomic_size_t head; /* consumer reads here */
  atomic_size_t tail; /* producer writes here */
} lfqueue_t;

void lfq_init(lfqueue_t *q) {
  memset(q->data, 0, sizeof(q->data));
  atomic_init(&q->head, 0);
  atomic_init(&q->tail, 0);
}

bool lfq_enqueue(lfqueue_t *q, int v) {
  size_t tail = atomic_load_explicit(&q->tail, memory_order_relaxed);
  size_t next = (tail + 1) & LFQUEUE_MASK;
  if (next == atomic_load_explicit(&q->head, memory_order_acquire))
    return false; /* full */
  q->data[tail] = v;
  atomic_store_explicit(&q->tail, next, memory_order_release);
  return true;
}

bool lfq_dequeue(lfqueue_t *q, int *out) {
  size_t head = atomic_load_explicit(&q->head, memory_order_relaxed);
  if (head == atomic_load_explicit(&q->tail, memory_order_acquire))
    return false; /* empty */
  if (out)
    *out = q->data[head];
  atomic_store_explicit(&q->head, (head + 1) & LFQUEUE_MASK,
                        memory_order_release);
  return true;
}

int main(void) {
  lfqueue_t q;
  lfq_init(&q);
  for (int i = 1; i <= 5; i++) {
    bool ok = lfq_enqueue(&q, i * 10);
    printf("enqueue %d: %s\n", i * 10, ok ? "ok" : "full");
  }
  int v;
  while (lfq_dequeue(&q, &v))
    printf("dequeue: %d\n", v);
  return 0;
}
