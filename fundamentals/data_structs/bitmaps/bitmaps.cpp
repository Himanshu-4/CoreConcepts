#include <array>
#include <cstdint>
#include <iostream>
#include <stdexcept>

template <size_t N> class Bitmap {
  static constexpr size_t WORDS = (N + 31) / 32;
  std::array<uint32_t, WORDS> words_{};

public:
  void set(size_t bit) { words_[bit / 32] |= (1u << (bit % 32)); }
  void clear(size_t bit) { words_[bit / 32] &= ~(1u << (bit % 32)); }
  void toggle(size_t bit) { words_[bit / 32] ^= (1u << (bit % 32)); }
  bool test(size_t bit) const {
    return !!(words_[bit / 32] & (1u << (bit % 32)));
  }

  unsigned popcount() const {
    unsigned cnt = 0;
    for (auto w : words_) {
      uint32_t v = w;
      while (v) {
        cnt += v & 1;
        v >>= 1;
      }
    }
    return cnt;
  }
  int ffs() const {
    for (size_t i = 0; i < WORDS; i++) {
      if (words_[i]) {
        uint32_t w = words_[i];
        int pos = 0;
        while (!(w & 1)) {
          w >>= 1;
          pos++;
        }
        return (int)(i * 32 + pos);
      }
    }
    return -1;
  }
};

int main() {
  Bitmap<128> bm;
  bm.set(0);
  bm.set(7);
  bm.set(31);
  bm.set(63);
  bm.set(127);
  std::cout << "bit 0: " << bm.test(0) << "\n";
  std::cout << "bit 7: " << bm.test(7) << "\n";
  std::cout << "bit 8: " << bm.test(8) << "\n";
  std::cout << "popcount: " << bm.popcount() << "\n";
  std::cout << "ffs: " << bm.ffs() << "\n";
  bm.clear(0);
  std::cout << "ffs after clear(0): " << bm.ffs() << "\n";
  return 0;
}
