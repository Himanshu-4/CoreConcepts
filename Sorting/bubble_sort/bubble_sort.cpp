#include <iostream>
#include <vector>

template <typename T> void bubble_sort(std::vector<T> &a) {
  for (size_t i = 0; i + 1 < a.size(); i++)
    for (size_t j = 0; j + 1 < a.size() - i; j++)
      if (a[j] > a[j + 1])
        std::swap(a[j], a[j + 1]);
}

int main() {
  std::vector<int> v = {5, 2, 8, 1, 9, 3, 6};
  bubble_sort(v);
  for (auto x : v)
    std::cout << x << " ";
  std::cout << "\n";
  return 0;
}
