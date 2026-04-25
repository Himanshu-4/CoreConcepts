#include <stdio.h>
#include <stdlib.h>

#define ROWS 4
#define COLS 4

/* Stack-allocated 2D array */
static void static_2d(void) {
  int mat[ROWS][COLS];
  int k = 1;
  for (int r = 0; r < ROWS; r++)
    for (int c = 0; c < COLS; c++)
      mat[r][c] = k++;

  printf("Static 2D array (row-major):\n");
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++)
      printf("%3d", mat[r][c]);
    printf("\n");
  }
}

/* Heap-allocated 2D array using flat layout */
static void dynamic_2d(void) {
  int *mat = malloc(ROWS * COLS * sizeof(int));
  if (!mat) {
    perror("malloc");
    return;
  }

  for (int r = 0; r < ROWS; r++)
    for (int c = 0; c < COLS; c++)
      mat[r * COLS + c] = r * COLS + c + 1;

  printf("\nDynamic 2D array (flat heap):\n");
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++)
      printf("%3d", mat[r * COLS + c]);
    printf("\n");
  }
  free(mat);
}

int main(void) {
  static_2d();
  dynamic_2d();
  return 0;
}
