#include <stdio.h>

int linear_search(const int *arr, int n, int target) {
  for (int i = 0; i < n; i++)
    if (arr[i] == target)
      return i;
  return -1;
}

int main(void) {
  int arr[] = {4, 2, 7, 1, 9, 5};
  int n = (int)(sizeof(arr) / sizeof(arr[0]));
  printf("Search 7 → idx %d\n", linear_search(arr, n, 7));
  printf("Search 3 → idx %d\n", linear_search(arr, n, 3));
  return 0;
}
