// Array-backed static queue — no malloc, bounded capacity
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define SQ_MAX 16

typedef struct {
  int data[SQ_MAX];
  size_t head, tail, count;
} static_queue_t;

void sq_init(static_queue_t *q) { memset(q, 0, sizeof(*q)); }
int sq_empty(static_queue_t *q) { return q->count == 0; }
int sq_full(static_queue_t *q) { return q->count == SQ_MAX; }

int sq_enqueue(static_queue_t *q, int v) {
  if (sq_full(q)) {
    fprintf(stderr, "sq full\n");
    return -1;
  }
  q->data[q->tail] = v;
  q->tail = (q->tail + 1) % SQ_MAX;
  q->count++;
  return 0;
}
int sq_dequeue(static_queue_t *q, int *out) {
  if (sq_empty(q)) {
    fprintf(stderr, "sq empty\n");
    return -1;
  }
  if (out)
    *out = q->data[q->head];
  q->head = (q->head + 1) % SQ_MAX;
  q->count--;
  return 0;
}
int sq_peek(static_queue_t *q, int *out) {
  if (sq_empty(q))
    return -1;
  if (out)
    *out = q->data[q->head];
  return 0;
}

int main(void) {
  static_queue_t q;
  sq_init(&q);
  for (int i = 1; i <= 5; i++)
    sq_enqueue(&q, i * 10);
  int v;
  sq_peek(&q, &v);
  printf("peek: %d\n", v);
  while (!sq_empty(&q)) {
    sq_dequeue(&q, &v);
    printf("dequeue: %d\n", v);
  }
  return 0;
}
