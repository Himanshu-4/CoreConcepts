#include <cstdint>
#include <iostream>

int main() {
  auto set_bit = [](uint32_t x, int n) { return x | (1u << n); };
  auto clear_bit = [](uint32_t x, int n) { return x & ~(1u << n); };
  auto toggle_bit = [](uint32_t x, int n) { return x ^ (1u << n); };
  auto test_bit = [](uint32_t x, int n) { return !!(x & (1u << n)); };
  auto lsb = [](uint32_t x) { return x & (uint32_t)(-(int32_t)x); };
  auto popcount = [](uint32_t x) {
    int c = 0;
    while (x) {
      x &= x - 1;
      c++;
    }
    return c;
  };
  auto is_pow2 = [](uint32_t x) { return x && !(x & (x - 1)); };
  auto next_pow2 = [](uint32_t x) -> uint32_t {
    if (!x)
      return 1;
    x--;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    return x + 1;
  };

  uint32_t v = 0b00001010u;
  std::cout << std::hex;
  std::cout << "v          = 0x" << v << "\n";
  std::cout << "set bit 0  = 0x" << set_bit(v, 0) << "\n";
  std::cout << "clear bit 1= 0x" << clear_bit(v, 1) << "\n";
  std::cout << std::dec;
  std::cout << "popcount   = " << popcount(v) << "\n";
  std::cout << "is_pow2(8) = " << is_pow2(8) << "\n";
  std::cout << "next_pow2(5)= " << next_pow2(5) << "\n";
  return 0;
}
