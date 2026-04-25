#include <iostream>
#include <vector>

template <typename T> void merge_sort(std::vector<T> &a, int l, int r) {
  if (l >= r)
    return;
  int m = l + (r - l) / 2;
  merge_sort(a, l, m);
  merge_sort(a, m + 1, r);
  std::vector<T> tmp;
  tmp.reserve(r - l + 1);
  int i = l, j = m + 1;
  while (i <= m && j <= r)
    tmp.push_back(a[i] <= a[j] ? a[i++] : a[j++]);
  while (i <= m)
    tmp.push_back(a[i++]);
  while (j <= r)
    tmp.push_back(a[j++]);
  for (int k = l; k <= r; k++)
    a[k] = tmp[k - l];
}

int main() {
  std::vector<int> v = {5, 2, 8, 1, 9, 3, 6};
  merge_sort(v, 0, (int)v.size() - 1);
  for (auto x : v)
    std::cout << x << " ";
  std::cout << "\n";
  return 0;
}
