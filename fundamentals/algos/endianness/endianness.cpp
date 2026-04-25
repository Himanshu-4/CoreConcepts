#include <bit>
#include <cstdint>
#include <iostream>

namespace endian {
uint16_t swap16(uint16_t x) { return (uint16_t)((x << 8) | (x >> 8)); }
uint32_t swap32(uint32_t x) {
  return ((x & 0xFF) << 24) | ((x & 0xFF00) << 8) | ((x & 0xFF0000) >> 8) |
         ((x >> 24) & 0xFF);
}
bool is_little() {
  union {
    uint32_t u;
    uint8_t b[4];
  } p{1};
  return p.b[0] == 1;
}
uint32_t hton32(uint32_t x) { return is_little() ? swap32(x) : x; }
uint32_t ntoh32(uint32_t x) { return hton32(x); }
} // namespace endian

int main() {
  std::cout << "System: " << (endian::is_little() ? "little" : "big")
            << "-endian\n";
  uint16_t v = 0x1234;
  std::cout << std::hex << "0x" << v << " swapped → 0x" << endian::swap16(v)
            << "\n";
  uint32_t net = endian::hton32(0xDEADBEEFu);
  std::cout << "hton32(0xDEADBEEF) = 0x" << net << "\n";
  std::cout << "ntoh32(back)       = 0x" << endian::ntoh32(net) << "\n";
  return 0;
}
