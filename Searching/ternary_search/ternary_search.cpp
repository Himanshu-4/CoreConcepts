#include <iostream>
#include <vector>
template <typename T> int ternary_search(const std::vector<T> &a, const T &t) {
  int lo = 0, hi = (int)a.size() - 1;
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
int main() {
  std::vector<int> v = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
  std::cout << "search 13 → " << ternary_search(v, 13) << "\n";
  std::cout << "search 8  → " << ternary_search(v, 8) << "\n";
}
