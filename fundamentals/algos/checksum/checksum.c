#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* Additive 8-bit checksum */
uint8_t checksum_additive(const uint8_t *data, size_t len) {
  uint8_t sum = 0;
  for (size_t i = 0; i < len; i++)
    sum += data[i];
  return (uint8_t)(~sum + 1); /* two's complement */
}

/* XOR checksum */
uint8_t checksum_xor(const uint8_t *data, size_t len) {
  uint8_t xr = 0;
  for (size_t i = 0; i < len; i++)
    xr ^= data[i];
  return xr;
}

/* Verify additive checksum (append checksum byte → sum must be 0) */
int checksum_verify(const uint8_t *data, size_t len, uint8_t cs) {
  uint8_t sum = 0;
  for (size_t i = 0; i < len; i++)
    sum += data[i];
  return (uint8_t)(sum + cs) == 0;
}

int main(void) {
  uint8_t pkt[] = {0x01, 0x02, 0x03, 0x04};
  size_t n = sizeof(pkt);

  uint8_t cs_add = checksum_additive(pkt, n);
  uint8_t cs_xor = checksum_xor(pkt, n);

  printf("Additive checksum: 0x%02X\n", cs_add);
  printf("XOR checksum:      0x%02X\n", cs_xor);
  printf("Verify additive:   %s\n",
         checksum_verify(pkt, n, cs_add) ? "OK" : "FAIL");
  return 0;
}
