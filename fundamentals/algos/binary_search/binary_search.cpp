#include <iostream>
#include <vector>

template <typename T>
int binary_search(const std::vector<T> &v, const T &target) {
  int lo = 0, hi = (int)v.size() - 1;
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (v[mid] == target)
      return mid;
    if (v[mid] < target)
      lo = mid + 1;
    else
      hi = mid - 1;
  }
  return -1;
}

template <typename T>
int lower_bound(const std::vector<T> &v, const T &target) {
  int lo = 0, hi = (int)v.size();
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (v[mid] < target)
      lo = mid + 1;
    else
      hi = mid;
  }
  return lo;
}

int main() {
  std::vector<int> v = {1, 3, 5, 7, 9, 11, 13};
  std::cout << "search 7  → " << binary_search(v, 7) << "\n";
  std::cout << "search 6  → " << binary_search(v, 6) << "\n";
  std::cout << "lb(6)     → " << lower_bound(v, 6) << "\n";
  return 0;
}
