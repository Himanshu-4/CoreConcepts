#include <iostream>
#include <vector>
template <typename T> int binary_search(const std::vector<T> &a, const T &t) {
  int lo = 0, hi = (int)a.size() - 1;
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
  std::vector<int> v = {1, 3, 5, 7, 9, 11, 13};
  std::cout << "search 7 → " << binary_search(v, 7) << "\n";
  std::cout << "search 6 → " << binary_search(v, 6) << "\n";
}
