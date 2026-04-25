#include <stddef.h>
#include <stdio.h>

/* Iterative binary search */
int binary_search(const int *arr, size_t n, int target) {
  size_t lo = 0, hi = n;
  while (lo < hi) {
    size_t mid = lo + (hi - lo) / 2;
    if (arr[mid] == target)
      return (int)mid;
    if (arr[mid] < target)
      lo = mid + 1;
    else
      hi = mid;
  }
  return -1;
}

/* Recursive variant */
static int bs_rec(const int *arr, int lo, int hi, int target) {
  if (lo > hi)
    return -1;
  int mid = lo + (hi - lo) / 2;
  if (arr[mid] == target)
    return mid;
  if (arr[mid] < target)
    return bs_rec(arr, mid + 1, hi, target);
  return bs_rec(arr, lo, mid - 1, target);
}

/* Lower bound: first index where arr[i] >= target */
int lower_bound(const int *arr, size_t n, int target) {
  size_t lo = 0, hi = n;
  while (lo < hi) {
    size_t mid = lo + (hi - lo) / 2;
    if (arr[mid] < target)
      lo = mid + 1;
    else
      hi = mid;
  }
  return (int)lo;
}

int main(void) {
  int arr[] = {1, 3, 5, 7, 9, 11, 13};
  int n = (int)(sizeof(arr) / sizeof(arr[0]));
  printf("iterative search 7 → idx %d\n", binary_search(arr, n, 7));
  printf("recursive search 1 → idx %d\n", bs_rec(arr, 0, n - 1, 1));
  printf("search 6 (miss) → idx %d\n", binary_search(arr, n, 6));
  printf("lower_bound(6) → %d\n", lower_bound(arr, n, 6));
  return 0;
}
