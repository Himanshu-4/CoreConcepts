#include <iostream>
#include <vector>

template <typename T>
int linear_search(const std::vector<T> &v, const T &target) {
  for (size_t i = 0; i < v.size(); i++)
    if (v[i] == target)
      return (int)i;
  return -1;
}

int main() {
  std::vector<int> v = {4, 2, 7, 1, 9, 5};
  std::cout << "Search 7 → " << linear_search(v, 7) << "\n";
  std::cout << "Search 3 → " << linear_search(v, 3) << "\n";
  return 0;
}
