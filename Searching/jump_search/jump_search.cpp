#include <cmath>
#include <iostream>
#include <vector>
template <typename T> int jump_search(const std::vector<T> &a, const T &t) {
  int n = (int)a.size(), step = (int)std::sqrt((double)n), prev = 0;
  while (a[std::min(step, n) - 1] < t) {
    prev = step;
    step += (int)std::sqrt((double)n);
    if (prev >= n)
      return -1;
  }
  for (int i = prev; i < std::min(step, n); i++)
    if (a[i] == t)
      return i;
  return -1;
}
int main() {
  std::vector<int> v = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21};
  std::cout << "search 15 → " << jump_search(v, 15) << "\n";
  std::cout << "search 4  → " << jump_search(v, 4) << "\n";
}
