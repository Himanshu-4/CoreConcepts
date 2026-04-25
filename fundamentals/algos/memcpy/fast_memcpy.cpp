#include <cstdint>
#include <cstring>
#include <iostream>
#include <vector>

void *fast_memcpy(void *dst, const void *src, size_t n) {
  uintptr_t d = (uintptr_t)dst;
  uintptr_t s = (uintptr_t)src;
  auto *d8 = static_cast<uint8_t *>(dst);
  auto *s8 = static_cast<const uint8_t *>(src);
  while (n > 0 && (d & 3)) {
    *d8++ = *s8++;
    d++;
    s++;
    n--;
  }
  if ((s & 3) == 0) {
    auto *dw = reinterpret_cast<uint32_t *>(d8);
    auto *sw = reinterpret_cast<const uint32_t *>(s8);
    while (n >= 4) {
      *dw++ = *sw++;
      n -= 4;
    }
    d8 = reinterpret_cast<uint8_t *>(dw);
    s8 = reinterpret_cast<const uint8_t *>(sw);
  }
  while (n--)
    *d8++ = *s8++;
  return dst;
}

int main() {
  std::vector<uint8_t> src(16), dst(16);
  for (int i = 0; i < 16; i++)
    src[i] = (uint8_t)i;
  fast_memcpy(dst.data(), src.data(), 16);
  std::cout << "memcpy: ";
  for (auto b : dst)
    std::cout << std::hex << (int)b << " ";
  std::cout << "\n";
  return 0;
}
