#include <iostream>
#include <vector>
template <typename T> int linear_search(const std::vector<T> &a, const T &t) {
  for (int i = 0; i < (int)a.size(); i++)
    if (a[i] == t)
      return i;
  return -1;
}
int main() {
  std::vector<int> v = {4, 2, 7, 1, 9, 5};
  std::cout << "search 7 → " << linear_search(v, 7) << "\n";
  std::cout << "search 3 → " << linear_search(v, 3) << "\n";
}
