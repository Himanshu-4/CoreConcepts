// Source: https://www.geeksforgeeks.org/dsa/how-do-dynamic-arrays-work/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int *data;
  size_t size;
  size_t capacity;
} dyn_arr_t;

dyn_arr_t *dyn_arr_init(size_t initial_cap) {
  dyn_arr_t *da = malloc(sizeof(dyn_arr_t));
  if (!da) {
    perror("malloc");
    return NULL;
  }
  da->data = malloc(initial_cap * sizeof(int));
  if (!da->data) {
    free(da);
    return NULL;
  }
  da->size = 0;
  da->capacity = initial_cap;
  return da;
}

static int grow(dyn_arr_t *da) {
  size_t new_cap = da->capacity * 2;
  int *tmp = realloc(da->data, new_cap * sizeof(int));
  if (!tmp) {
    perror("realloc");
    return -1;
  }
  da->data = tmp;
  da->capacity = new_cap;
  return 0;
}

static int shrink(dyn_arr_t *da) {
  size_t new_cap = da->size ? da->size : 1;
  int *tmp = realloc(da->data, new_cap * sizeof(int));
  if (!tmp)
    return -1;
  da->data = tmp;
  da->capacity = new_cap;
  return 0;
}

int dyn_arr_push(dyn_arr_t *da, int val) {
  if (da->size == da->capacity && grow(da) < 0)
    return -1;
  da->data[da->size++] = val;
  return 0;
}

int dyn_arr_pop(dyn_arr_t *da, int *out) {
  if (da->size == 0) {
    fprintf(stderr, "pop: empty\n");
    return -1;
  }
  if (out)
    *out = da->data[--da->size];
  if (da->size <= da->capacity / 2)
    shrink(da);
  return 0;
}

int dyn_arr_insert(dyn_arr_t *da, size_t idx, int val) {
  if (idx > da->size)
    return -1;
  if (da->size == da->capacity && grow(da) < 0)
    return -1;
  memmove(&da->data[idx + 1], &da->data[idx], (da->size - idx) * sizeof(int));
  da->data[idx] = val;
  da->size++;
  return 0;
}

int dyn_arr_delete(dyn_arr_t *da, size_t idx) {
  if (idx >= da->size)
    return -1;
  memmove(&da->data[idx], &da->data[idx + 1],
          (da->size - idx - 1) * sizeof(int));
  da->size--;
  if (da->size <= da->capacity / 2)
    shrink(da);
  return 0;
}

int dyn_arr_search(const dyn_arr_t *da, int val) {
  for (size_t i = 0; i < da->size; i++)
    if (da->data[i] == val)
      return (int)i;
  return -1;
}

void dyn_arr_print(const dyn_arr_t *da) {
  printf("[ ");
  for (size_t i = 0; i < da->size; i++)
    printf("%d ", da->data[i]);
  printf("] size=%zu cap=%zu\n", da->size, da->capacity);
}

void dyn_arr_free(dyn_arr_t *da) {
  if (da) {
    free(da->data);
    free(da);
  }
}

int main(void) {
  dyn_arr_t *da = dyn_arr_init(2);
  for (int i = 1; i <= 10; i++)
    dyn_arr_push(da, i);
  printf("After 10 pushes: ");
  dyn_arr_print(da);

  dyn_arr_insert(da, 3, 99);
  printf("After insert 99 at idx 3: ");
  dyn_arr_print(da);

  int v;
  dyn_arr_pop(da, &v);
  printf("Popped: %d — ", v);
  dyn_arr_print(da);

  dyn_arr_delete(da, 3);
  printf("After delete idx 3: ");
  dyn_arr_print(da);

  printf("Search 5 → idx %d\n", dyn_arr_search(da, 5));

  dyn_arr_free(da);
  return 0;
}
