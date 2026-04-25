#include <iostream>
#include <vector>

template <typename T> static int partition(std::vector<T> &a, int l, int r) {
  // Median-of-three pivot
  int m = l + (r - l) / 2;
  if (a[m] < a[l])
    std::swap(a[l], a[m]);
  if (a[r] < a[l])
    std::swap(a[l], a[r]);
  if (a[m] < a[r])
    std::swap(a[m], a[r]);
  T pivot = a[r];
  int i = l - 1;
  for (int j = l; j < r; j++)
    if (a[j] <= pivot)
      std::swap(a[++i], a[j]);
  std::swap(a[i + 1], a[r]);
  return i + 1;
}

template <typename T> void quick_sort(std::vector<T> &a, int l, int r) {
  if (l < r) {
    int p = partition(a, l, r);
    quick_sort(a, l, p - 1);
    quick_sort(a, p + 1, r);
  }
}

int main() {
  std::vector<int> v = {5, 2, 8, 1, 9, 3, 6};
  quick_sort(v, 0, (int)v.size() - 1);
  for (auto x : v)
    std::cout << x << " ";
  std::cout << "\n";
  return 0;
}
