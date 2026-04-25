#include <array>
#include <iostream>
#include <stdexcept>

template <size_t MAX = 64, bool IS_MIN = true> class Heap {
  std::array<int, MAX> data_{};
  size_t size_{0};

  bool prior(int a, int b) { return IS_MIN ? a < b : a > b; }
  void swap(size_t i, size_t j) {
    int t = data_[i];
    data_[i] = data_[j];
    data_[j] = t;
  }

public:
  bool empty() const { return size_ == 0; }
  size_t size() const { return size_; }
  int top() const { return data_[0]; }

  void push(int v) {
    if (size_ >= MAX)
      throw std::overflow_error("heap full");
    data_[size_] = v;
    size_t i = size_++;
    while (i > 0) {
      size_t p = (i - 1) / 2;
      if (!prior(data_[i], data_[p]))
        break;
      swap(i, p);
      i = p;
    }
  }
  int pop() {
    if (empty())
      throw std::underflow_error("heap empty");
    int v = data_[0];
    data_[0] = data_[--size_];
    size_t i = 0;
    while (true) {
      size_t l = 2 * i + 1, r = 2 * i + 2, s = i;
      if (l < size_ && prior(data_[l], data_[s]))
        s = l;
      if (r < size_ && prior(data_[r], data_[s]))
        s = r;
      if (s == i)
        break;
      swap(i, s);
      i = s;
    }
    return v;
  }
};

int main() {
  Heap<64, true> min_h;
  for (int v : {5, 3, 8, 1, 9, 2, 7})
    min_h.push(v);
  std::cout << "Min-heap sorted: ";
  while (!min_h.empty())
    std::cout << min_h.pop() << " ";
  std::cout << "\n";

  Heap<64, false> max_h;
  for (int v : {5, 3, 8, 1, 9, 2, 7})
    max_h.push(v);
  std::cout << "Max-heap sorted: ";
  while (!max_h.empty())
    std::cout << max_h.pop() << " ";
  std::cout << "\n";
  return 0;
}
