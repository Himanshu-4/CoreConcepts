#include <array>
#include <iostream>
#include <stdexcept>

template <typename T, size_t CAP> class StaticQueue {
  std::array<T, CAP> data_{};
  size_t head_{0}, tail_{0}, count_{0};

public:
  bool empty() const { return count_ == 0; }
  bool full() const { return count_ == CAP; }
  size_t size() const { return count_; }

  void enqueue(const T &v) {
    if (full())
      throw std::overflow_error("queue full");
    data_[tail_] = v;
    tail_ = (tail_ + 1) % CAP;
    count_++;
  }
  T dequeue() {
    if (empty())
      throw std::underflow_error("queue empty");
    T v = data_[head_];
    head_ = (head_ + 1) % CAP;
    count_--;
    return v;
  }
  const T &peek() const {
    if (empty())
      throw std::underflow_error("queue empty");
    return data_[head_];
  }
};

int main() {
  StaticQueue<int, 16> q;
  for (int i = 1; i <= 5; i++)
    q.enqueue(i * 10);
  std::cout << "peek: " << q.peek() << "\n";
  while (!q.empty())
    std::cout << "dequeue: " << q.dequeue() << "\n";
  return 0;
}
