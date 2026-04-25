#include <array>
#include <cstdint>
#include <iostream>
#include <stdexcept>

template <size_t SIZE> class RingBuffer {
  static_assert((SIZE & (SIZE - 1)) == 0, "SIZE must be power of 2");
  std::array<uint8_t, SIZE> buf_{};
  uint32_t head_{0}, tail_{0};

public:
  bool empty() const { return head_ == tail_; }
  bool full() const { return (tail_ - head_) == SIZE; }
  size_t count() const { return tail_ - head_; }

  bool push(uint8_t b) {
    if (full())
      return false;
    buf_[tail_++ & (SIZE - 1)] = b;
    return true;
  }
  bool pop(uint8_t &out) {
    if (empty())
      return false;
    out = buf_[head_++ & (SIZE - 1)];
    return true;
  }
  size_t write(const uint8_t *data, size_t len) {
    size_t n = 0;
    while (n < len && push(data[n]))
      n++;
    return n;
  }
  size_t read(uint8_t *data, size_t len) {
    size_t n = 0;
    while (n < len && pop(data[n]))
      n++;
    return n;
  }
};

int main() {
  RingBuffer<8> rb;
  uint8_t msg[] = {1, 2, 3, 4, 5};
  rb.write(msg, 5);
  std::cout << "count: " << rb.count() << "\n";
  uint8_t out[8];
  size_t n = rb.read(out, 8);
  std::cout << "read " << n << ": ";
  for (size_t i = 0; i < n; i++)
    std::cout << (int)out[i] << " ";
  std::cout << "\n";
  return 0;
}
