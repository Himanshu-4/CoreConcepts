#include <stdio.h>
#include <string.h>

#define CAP 8

typedef struct {
  int data[CAP];
  size_t head;
  size_t tail;
  size_t count;
} circ_arr_t;

void circ_init(circ_arr_t *c) { memset(c, 0, sizeof(*c)); }

int circ_push_back(circ_arr_t *c, int val) {
  if (c->count == CAP) {
    fprintf(stderr, "full\n");
    return -1;
  }
  c->data[c->tail] = val;
  c->tail = (c->tail + 1) % CAP;
  c->count++;
  return 0;
}

int circ_push_front(circ_arr_t *c, int val) {
  if (c->count == CAP) {
    fprintf(stderr, "full\n");
    return -1;
  }
  c->head = (c->head + CAP - 1) % CAP;
  c->data[c->head] = val;
  c->count++;
  return 0;
}

int circ_pop_front(circ_arr_t *c, int *out) {
  if (c->count == 0) {
    fprintf(stderr, "empty\n");
    return -1;
  }
  if (out)
    *out = c->data[c->head];
  c->head = (c->head + 1) % CAP;
  c->count--;
  return 0;
}

int circ_get(const circ_arr_t *c, size_t idx, int *out) {
  if (idx >= c->count)
    return -1;
  *out = c->data[(c->head + idx) % CAP];
  return 0;
}

void circ_print(const circ_arr_t *c) {
  printf("[ ");
  for (size_t i = 0; i < c->count; i++) {
    int v;
    circ_get(c, i, &v);
    printf("%d ", v);
  }
  printf("] count=%zu\n", c->count);
}

int main(void) {
  circ_arr_t c;
  circ_init(&c);
  for (int i = 1; i <= 6; i++)
    circ_push_back(&c, i);
  printf("After 6 push_back: ");
  circ_print(&c);

  circ_push_front(&c, 0);
  printf("After push_front 0: ");
  circ_print(&c);

  int v;
  circ_pop_front(&c, &v);
  printf("pop_front → %d: ", v);
  circ_print(&c);
  return 0;
}
