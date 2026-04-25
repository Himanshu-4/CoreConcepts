#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* --- Pointer arithmetic --- */
static void pointer_arithmetic(void) {
  int arr[] = {10, 20, 30, 40, 50};
  int *p = arr;
  printf("Pointer arithmetic:\n");
  for (int i = 0; i < 5; i++)
    printf("  *(p+%d) = %d  addr=%p\n", i, *(p + i), (void *)(p + i));
}

/* --- Function pointers --- */
typedef int (*compare_fn)(int, int);
static int cmp_asc(int a, int b) { return a - b; }
static int cmp_desc(int a, int b) { return b - a; }

static void swap(int *a, int *b) {
  int t = *a;
  *a = *b;
  *b = t;
}

static void sort_with_fn(int *arr, int n, compare_fn cmp) {
  for (int i = 0; i < n - 1; i++)
    for (int j = 0; j < n - i - 1; j++)
      if (cmp(arr[j], arr[j + 1]) > 0)
        swap(&arr[j], &arr[j + 1]);
}

/* --- void* generics (memcpy/cast pattern) --- */
static void print_raw_bytes(const void *ptr, size_t len) {
  const uint8_t *b = (const uint8_t *)ptr;
  printf("Raw bytes: ");
  for (size_t i = 0; i < len; i++)
    printf("%02X ", b[i]);
  printf("\n");
}

int main(void) {
  pointer_arithmetic();

  int arr[] = {5, 2, 8, 1, 9};
  int n = 5;
  sort_with_fn(arr, n, cmp_asc);
  printf("Ascending:  ");
  for (int i = 0; i < n; i++)
    printf("%d ", arr[i]);
  printf("\n");
  sort_with_fn(arr, n, cmp_desc);
  printf("Descending: ");
  for (int i = 0; i < n; i++)
    printf("%d ", arr[i]);
  printf("\n");

  float f = 3.14f;
  print_raw_bytes(&f, sizeof(f));

  /* Pointer-to-pointer */
  int x = 42;
  int *px = &x;
  int **ppx = &px;
  printf("**ppx = %d\n", **ppx);
  return 0;
}
