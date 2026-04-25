// Conceptual lock-free SPSC queue using C++11 atomics
// Source: https://www.kernel.org/doc/html/latest/core-api/circular-buffers.html
#include <array>
#include <atomic>
#include <iostream>

template <typename T, size_t SIZE> class LFQueue {
  static_assert((SIZE & (SIZE - 1)) == 0, "SIZE must be power of 2");
  static constexpr size_t MASK = SIZE - 1;
  std::array<T, SIZE> data_{};
  std::atomic<size_t> head_{0};
  std::atomic<size_t> tail_{0};

public:
  bool enqueue(const T &v) {
    size_t tail = tail_.load(std::memory_order_relaxed);
    size_t next = (tail + 1) & MASK;
    if (next == head_.load(std::memory_order_acquire))
      return false;
    data_[tail] = v;
    tail_.store(next, std::memory_order_release);
    return true;
  }
  bool dequeue(T &out) {
    size_t head = head_.load(std::memory_order_relaxed);
    if (head == tail_.load(std::memory_order_acquire))
      return false;
    out = data_[head];
    head_.store((head + 1) & MASK, std::memory_order_release);
    return true;
  }
  bool empty() const { return head_.load() == tail_.load(); }
};

int main() {
  LFQueue<int, 8> q;
  for (int i = 1; i <= 5; i++)
    std::cout << "enqueue " << i * 10 << ": "
              << (q.enqueue(i * 10) ? "ok" : "full") << "\n";
  int v;
  while (q.dequeue(v))
    std::cout << "dequeue: " << v << "\n";
  return 0;
}
