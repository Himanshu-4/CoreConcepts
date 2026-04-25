#include <iostream>
#include <vector>
template <typename T> int exp_search(const std::vector<T> &a, const T &t) {
  if (a.empty())
    return -1;
  if (a[0] == t)
    return 0;
  int i = 1, n = (int)a.size();
  while (i < n && a[i] <= t)
    i *= 2;
  int lo = i / 2, hi = std::min(i, n - 1);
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
int main() {
  std::vector<int> v = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
  std::cout << "search 13 → " << exp_search(v, 13) << "\n";
  std::cout << "search 4  → " << exp_search(v, 4) << "\n";
}
