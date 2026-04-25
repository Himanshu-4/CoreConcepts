#include <stdio.h>

int linear_search(const int *a, int n, int target) {
  for (int i = 0; i < n; i++)
    if (a[i] == target)
      return i;
  return -1;
}
int main(void) {
  int a[] = {4, 2, 7, 1, 9, 5};
  printf("search 7 → %d\n", linear_search(a, 6, 7));
  printf("search 3 → %d\n", linear_search(a, 6, 3));
  return 0;
}
