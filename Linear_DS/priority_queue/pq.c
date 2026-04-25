// Min-heap based priority queue — static array, no malloc
#include <stddef.h>
#include <stdio.h>

#define PQ_MAX 64

typedef struct {
  int key;
  int val;
} pq_item_t;
typedef struct {
  pq_item_t data[PQ_MAX];
  size_t size;
} pq_t;

void pq_init(pq_t *pq) { pq->size = 0; }
int pq_empty(pq_t *pq) { return pq->size == 0; }
size_t pq_size(pq_t *pq) { return pq->size; }

static void swap_items(pq_item_t *a, pq_item_t *b) {
  pq_item_t t = *a;
  *a = *b;
  *b = t;
}

int pq_push(pq_t *pq, int key, int val) {
  if (pq->size >= PQ_MAX) {
    fprintf(stderr, "pq full\n");
    return -1;
  }
  pq->data[pq->size] = (pq_item_t){key, val};
  size_t i = pq->size++;
  while (i > 0) {
    size_t p = (i - 1) / 2;
    if (pq->data[p].key <= pq->data[i].key)
      break;
    swap_items(&pq->data[p], &pq->data[i]);
    i = p;
  }
  return 0;
}

pq_item_t pq_top(pq_t *pq) { return pq->data[0]; }

int pq_pop(pq_t *pq, pq_item_t *out) {
  if (pq_empty(pq))
    return -1;
  if (out)
    *out = pq->data[0];
  pq->data[0] = pq->data[--pq->size];
  size_t i = 0;
  while (1) {
    size_t l = 2 * i + 1, r = 2 * i + 2, smallest = i;
    if (l < pq->size && pq->data[l].key < pq->data[smallest].key)
      smallest = l;
    if (r < pq->size && pq->data[r].key < pq->data[smallest].key)
      smallest = r;
    if (smallest == i)
      break;
    swap_items(&pq->data[i], &pq->data[smallest]);
    i = smallest;
  }
  return 0;
}

int main(void) {
  pq_t pq;
  pq_init(&pq);
  pq_push(&pq, 3, 300);
  pq_push(&pq, 1, 100);
  pq_push(&pq, 4, 400);
  pq_push(&pq, 2, 200);
  printf("size=%zu, min key=%d\n", pq_size(&pq), pq_top(&pq).key);
  pq_item_t it;
  while (!pq_empty(&pq)) {
    pq_pop(&pq, &it);
    printf("pop key=%d val=%d\n", it.key, it.val);
  }
  return 0;
}
