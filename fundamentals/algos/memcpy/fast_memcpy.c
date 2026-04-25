#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* Word-aligned memcpy — copies word-at-a-time when aligned */
void *fast_memcpy(void *dst, const void *src, size_t n) {
  uintptr_t d = (uintptr_t)dst;
  uintptr_t s = (uintptr_t)src;
  uint8_t *d8 = (uint8_t *)dst;
  const uint8_t *s8 = (const uint8_t *)src;

  /* Copy byte-by-byte until dst is word-aligned */
  while (n > 0 && (d & (sizeof(uint32_t) - 1))) {
    *d8++ = *s8++;
    d++;
    s++;
    n--;
  }

  /* Word-aligned bulk copy */
  if ((s & (sizeof(uint32_t) - 1)) == 0) {
    uint32_t *dw = (uint32_t *)d8;
    const uint32_t *sw = (const uint32_t *)s8;
    while (n >= sizeof(uint32_t)) {
      *dw++ = *sw++;
      n -= sizeof(uint32_t);
    }
    d8 = (uint8_t *)dw;
    s8 = (const uint8_t *)sw;
  }

  /* Remaining bytes */
  while (n--)
    *d8++ = *s8++;
  return dst;
}

/* Overlapping-safe memmove using fast_memcpy internally */
void *fast_memmove(void *dst, const void *src, size_t n) {
  uint8_t *d = (uint8_t *)dst;
  const uint8_t *s = (const uint8_t *)src;
  if (d < s || d >= s + n) {
    return fast_memcpy(dst, src, n);
  }
  /* Copy backwards for overlapping forward regions */
  d += n;
  s += n;
  while (n--)
    *--d = *--s;
  return dst;
}

int main(void) {
  uint8_t src[16], dst[16];
  for (int i = 0; i < 16; i++)
    src[i] = (uint8_t)i;

  fast_memcpy(dst, src, 16);
  printf("memcpy: ");
  for (int i = 0; i < 16; i++)
    printf("%02X ", dst[i]);
  printf("\n");

  uint8_t buf[] = {1, 2, 3, 4, 5, 6, 7, 8};
  fast_memmove(buf + 2, buf, 6); /* overlapping */
  printf("memmove (overlap +2): ");
  for (int i = 0; i < 8; i++)
    printf("%d ", buf[i]);
  printf("\n");
  return 0;
}
