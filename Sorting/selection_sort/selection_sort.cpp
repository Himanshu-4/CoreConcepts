#include <iostream>
#include <vector>

template <typename T> void selection_sort(std::vector<T> &a) {
  for (size_t i = 0; i + 1 < a.size(); i++) {
    size_t m = i;
    for (size_t j = i + 1; j < a.size(); j++)
      if (a[j] < a[m])
        m = j;
    if (m != i)
      std::swap(a[i], a[m]);
  }
}

int main() {
  std::vector<int> v = {5, 2, 8, 1, 9, 3, 6};
  selection_sort(v);
  for (auto x : v)
    std::cout << x << " ";
  std::cout << "\n";
  return 0;
}
