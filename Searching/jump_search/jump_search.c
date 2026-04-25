#include <math.h>
#include <stdio.h>
int jump_search(const int *a, int n, int t) {
  int step = (int)sqrt((double)n), prev = 0;
  while (a[step < n ? step : n - 1] < t) {
    prev = step;
    step += (int)sqrt((double)n);
    if (prev >= n)
      return -1;
  }
  for (int i = prev; i < (step < n ? step : n); i++)
    if (a[i] == t)
      return i;
  return -1;
}
int main(void) {
  int a[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21};
  printf("search 15 → %d\n", jump_search(a, 11, 15));
  printf("search 4  → %d\n", jump_search(a, 11, 4));
  return 0;
}
