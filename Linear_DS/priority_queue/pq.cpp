#include <array>
#include <iostream>
#include <stdexcept>

template <typename T, size_t MAX = 64> class MinPQ {
  struct Item {
    int key;
    T val;
  };
  std::array<Item, MAX> data_{};
  size_t size_{0};

  void swap(size_t a, size_t b) {
    Item t = data_[a];
    data_[a] = data_[b];
    data_[b] = t;
  }

public:
  bool empty() const { return size_ == 0; }
  size_t size() const { return size_; }

  void push(int key, const T &val) {
    if (size_ >= MAX)
      throw std::overflow_error("pq full");
    data_[size_] = {key, val};
    size_t i = size_++;
    while (i > 0) {
      size_t p = (i - 1) / 2;
      if (data_[p].key <= data_[i].key)
        break;
      swap(p, i);
      i = p;
    }
  }
  const Item &top() const { return data_[0]; }
  Item pop() {
    if (empty())
      throw std::underflow_error("pq empty");
    Item out = data_[0];
    data_[0] = data_[--size_];
    size_t i = 0;
    while (true) {
      size_t l = 2 * i + 1, r = 2 * i + 2, s = i;
      if (l < size_ && data_[l].key < data_[s].key)
        s = l;
      if (r < size_ && data_[r].key < data_[s].key)
        s = r;
      if (s == i)
        break;
      swap(i, s);
      i = s;
    }
    return out;
  }
};

int main() {
  MinPQ<int> pq;
  pq.push(3, 300);
  pq.push(1, 100);
  pq.push(4, 400);
  pq.push(2, 200);
  std::cout << "size=" << pq.size() << " min=" << pq.top().key << "\n";
  while (!pq.empty()) {
    auto it = pq.pop();
    std::cout << "pop key=" << it.key << " val=" << it.val << "\n";
  }
  return 0;
}
