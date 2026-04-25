#include <stdio.h>
int binary_search_range(const int *a, int lo, int hi, int t) {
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
int exp_search(const int *a, int n, int t) {
  if (n == 0)
    return -1;
  if (a[0] == t)
    return 0;
  int i = 1;
  while (i < n && a[i] <= t)
    i *= 2;
  return binary_search_range(a, i / 2, (i < n ? i : n - 1), t);
}
int main(void) {
  int a[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
  printf("search 13 → %d\n", exp_search(a, 10, 13));
  printf("search 4  → %d\n", exp_search(a, 10, 4));
  return 0;
}
