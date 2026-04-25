#include <stdio.h>
int ternary_search(const int *a, int n, int t) {
  int lo = 0, hi = n - 1;
  while (lo <= hi) {
    int m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
    if (a[m1] == t)
      return m1;
    if (a[m2] == t)
      return m2;
    if (t < a[m1])
      hi = m1 - 1;
    else if (t > a[m2])
      lo = m2 + 1;
    else {
      lo = m1 + 1;
      hi = m2 - 1;
    }
  }
  return -1;
}
int main(void) {
  int a[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
  printf("search 13 → %d\n", ternary_search(a, 10, 13));
  printf("search 8  → %d\n", ternary_search(a, 10, 8));
  return 0;
}
