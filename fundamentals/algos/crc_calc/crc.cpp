// Source: https://en.wikipedia.org/wiki/Cyclic_redundancy_check
#include <array>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>

class CRC16 {
  std::array<uint16_t, 256> table_;

public:
  explicit CRC16(uint16_t poly = 0x8005) {
    for (uint16_t i = 0; i < 256; i++) {
      uint16_t crc = i << 8;
      for (int j = 0; j < 8; j++)
        crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ poly)
                             : (uint16_t)(crc << 1);
      table_[i] = crc;
    }
  }
  uint16_t compute(const uint8_t *data, size_t len,
                   uint16_t init = 0xFFFF) const {
    uint16_t crc = init;
    for (size_t i = 0; i < len; i++)
      crc = (uint16_t)((crc << 8) ^ table_[(crc >> 8) ^ data[i]]);
    return crc;
  }
};

class CRC32 {
  std::array<uint32_t, 256> table_;

public:
  explicit CRC32(uint32_t poly = 0xEDB88320u) {
    for (uint32_t i = 0; i < 256; i++) {
      uint32_t c = i;
      for (int j = 0; j < 8; j++)
        c = (c & 1) ? (poly ^ (c >> 1)) : (c >> 1);
      table_[i] = c;
    }
  }
  uint32_t compute(const uint8_t *data, size_t len,
                   uint32_t init = 0xFFFFFFFFu) const {
    uint32_t crc = init;
    for (size_t i = 0; i < len; i++)
      crc = table_[(crc ^ data[i]) & 0xFF] ^ (crc >> 8);
    return crc ^ 0xFFFFFFFFu;
  }
};

int main() {
  const uint8_t data[] = {'h', 'e', 'l', 'l', 'o', ' ', 'e',
                          'm', 'b', 'e', 'd', 'd', 'e', 'd'};
  size_t n = sizeof(data);

  CRC16 crc16;
  CRC32 crc32;

  std::cout << std::hex << std::uppercase;
  std::cout << "CRC-16: 0x" << std::setw(4) << std::setfill('0')
            << crc16.compute(data, n) << "\n";
  std::cout << "CRC-32: 0x" << std::setw(8) << std::setfill('0')
            << crc32.compute(data, n) << "\n";
  return 0;
}
