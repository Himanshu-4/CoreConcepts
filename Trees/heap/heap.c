// Min/Max heap — static array, both variants in one file
#include <stddef.h>
#include <stdio.h>

#define HEAP_MAX 64

typedef struct {
  int data[HEAP_MAX];
  size_t size;
} heap_t;

void heap_init(heap_t *h) { h->size = 0; }

static void swap(int *a, int *b) {
  int t = *a;
  *a = *b;
  *b = t;
}

/* Min-heap push */
int min_heap_push(heap_t *h, int v) {
  if (h->size >= HEAP_MAX)
    return -1;
  h->data[h->size] = v;
  size_t i = h->size++;
  while (i > 0) {
    size_t p = (i - 1) / 2;
    if (h->data[p] <= h->data[i])
      break;
    swap(&h->data[p], &h->data[i]);
    i = p;
  }
  return 0;
}
int min_heap_pop(heap_t *h, int *out) {
  if (!h->size)
    return -1;
  if (out)
    *out = h->data[0];
  h->data[0] = h->data[--h->size];
  size_t i = 0;
  while (1) {
    size_t l = 2 * i + 1, r = 2 * i + 2, s = i;
    if (l < h->size && h->data[l] < h->data[s])
      s = l;
    if (r < h->size && h->data[r] < h->data[s])
      s = r;
    if (s == i)
      break;
    swap(&h->data[i], &h->data[s]);
    i = s;
  }
  return 0;
}

/* Max-heap push */
int max_heap_push(heap_t *h, int v) {
  if (h->size >= HEAP_MAX)
    return -1;
  h->data[h->size] = v;
  size_t i = h->size++;
  while (i > 0) {
    size_t p = (i - 1) / 2;
    if (h->data[p] >= h->data[i])
      break;
    swap(&h->data[p], &h->data[i]);
    i = p;
  }
  return 0;
}
int max_heap_pop(heap_t *h, int *out) {
  if (!h->size)
    return -1;
  if (out)
    *out = h->data[0];
  h->data[0] = h->data[--h->size];
  size_t i = 0;
  while (1) {
    size_t l = 2 * i + 1, r = 2 * i + 2, s = i;
    if (l < h->size && h->data[l] > h->data[s])
      s = l;
    if (r < h->size && h->data[r] > h->data[s])
      s = r;
    if (s == i)
      break;
    swap(&h->data[i], &h->data[s]);
    i = s;
  }
  return 0;
}

int main(void) {
  heap_t h;
  heap_init(&h);
  int vals[] = {5, 3, 8, 1, 9, 2, 7};
  for (int i = 0; i < 7; i++)
    min_heap_push(&h, vals[i]);
  printf("Min-heap sorted: ");
  int v;
  while (h.size) {
    min_heap_pop(&h, &v);
    printf("%d ", v);
  }
  printf("\n");

  heap_init(&h);
  for (int i = 0; i < 7; i++)
    max_heap_push(&h, vals[i]);
  printf("Max-heap sorted: ");
  while (h.size) {
    max_heap_pop(&h, &v);
    printf("%d ", v);
  }
  printf("\n");
  return 0;
}
