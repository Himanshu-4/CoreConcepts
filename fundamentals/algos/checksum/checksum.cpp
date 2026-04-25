#include <cstdint>
#include <iostream>
#include <vector>

uint8_t checksum_additive(const std::vector<uint8_t> &data) {
  uint8_t sum = 0;
  for (auto b : data)
    sum += b;
  return (uint8_t)(~sum + 1);
}
uint8_t checksum_xor(const std::vector<uint8_t> &data) {
  uint8_t x = 0;
  for (auto b : data)
    x ^= b;
  return x;
}
bool checksum_verify(const std::vector<uint8_t> &data, uint8_t cs) {
  uint8_t sum = 0;
  for (auto b : data)
    sum += b;
  return (uint8_t)(sum + cs) == 0;
}

int main() {
  std::vector<uint8_t> pkt = {0x01, 0x02, 0x03, 0x04};
  auto cs = checksum_additive(pkt);
  std::cout << "Additive CS: 0x" << std::hex << (int)cs << "\n";
  std::cout << "XOR CS:      0x" << (int)checksum_xor(pkt) << "\n";
  std::cout << "Verify: " << (checksum_verify(pkt, cs) ? "OK" : "FAIL") << "\n";
  return 0;
}
