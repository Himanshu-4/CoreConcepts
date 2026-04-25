#include <stdint.h>
#include <stdio.h>

static uint16_t swap16(uint16_t x) { return (uint16_t)((x << 8) | (x >> 8)); }
static uint32_t swap32(uint32_t x) {
  return ((x & 0x000000FFu) << 24) | ((x & 0x0000FF00u) << 8) |
         ((x & 0x00FF0000u) >> 8) | ((x & 0xFF000000u) >> 24);
}
static uint64_t swap64(uint64_t x) {
  uint64_t lo = swap32((uint32_t)(x & 0xFFFFFFFFu));
  uint64_t hi = swap32((uint32_t)(x >> 32));
  return (lo << 32) | hi;
}

static int is_little_endian(void) {
  union {
    uint32_t u;
    uint8_t b[4];
  } p = {.u = 1};
  return p.b[0] == 1;
}

/* Host-to-big-endian (network byte order) */
static uint32_t hton32(uint32_t x) {
  return is_little_endian() ? swap32(x) : x;
}
static uint32_t ntoh32(uint32_t x) { return hton32(x); }

int main(void) {
  printf("System is %s-endian\n", is_little_endian() ? "little" : "big");

  uint16_t v16 = 0x1234;
  printf("0x%04X swapped → 0x%04X\n", v16, swap16(v16));

  uint32_t v32 = 0x12345678;
  printf("0x%08X swapped → 0x%08X\n", v32, swap32(v32));

  uint32_t net = hton32(0xDEADBEEF);
  printf("hton32(0xDEADBEEF) = 0x%08X\n", net);
  printf("ntoh32(back)       = 0x%08X\n", ntoh32(net));
  return 0;
}
