#include <stddef.h>
#include <stdio.h>
int binary_search(const int *a, int n, int t) {
  int lo = 0, hi = n - 1;
  while (lo <= hi) {
    int m = lo + (hi - lo) / 2;
    if (a[m] == t)
      return m;
    if (a[m] < t)
      lo = m + 1;
    else
      hi = m - 1;
  }
  return -1;
}
int main(void) {
  int a[] = {1, 3, 5, 7, 9, 11, 13};
  printf("search 7  → %d\n", binary_search(a, 7, 7));
  printf("search 6  → %d\n", binary_search(a, 7, 6));
  return 0;
}
