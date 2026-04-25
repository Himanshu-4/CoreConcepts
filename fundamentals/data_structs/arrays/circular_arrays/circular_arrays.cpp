#include <array>
#include <iostream>
#include <stdexcept>

template <typename T, size_t CAP> class CircularArray {
  std::array<T, CAP> data_{};
  size_t head_{0}, tail_{0}, count_{0};

public:
  bool empty() const { return count_ == 0; }
  bool full() const { return count_ == CAP; }
  size_t size() const { return count_; }

  void push_back(const T &v) {
    if (full())
      throw std::overflow_error("CircularArray full");
    data_[tail_] = v;
    tail_ = (tail_ + 1) % CAP;
    count_++;
  }
  void push_front(const T &v) {
    if (full())
      throw std::overflow_error("CircularArray full");
    head_ = (head_ + CAP - 1) % CAP;
    data_[head_] = v;
    count_++;
  }
  T pop_front() {
    if (empty())
      throw std::underflow_error("CircularArray empty");
    T v = data_[head_];
    head_ = (head_ + 1) % CAP;
    count_--;
    return v;
  }
  T &operator[](size_t i) { return data_[(head_ + i) % CAP]; }

  void print() const {
    std::cout << "[ ";
    for (size_t i = 0; i < count_; i++)
      std::cout << data_[(head_ + i) % CAP] << " ";
    std::cout << "] count=" << count_ << "\n";
  }
};

int main() {
  CircularArray<int, 8> ca;
  for (int i = 1; i <= 6; i++)
    ca.push_back(i);
  ca.print();
  ca.push_front(0);
  std::cout << "After push_front(0): ";
  ca.print();
  int v = ca.pop_front();
  std::cout << "pop_front → " << v << ": ";
  ca.print();
  return 0;
}
