#include <stdint.h>
#include <stdio.h>

/* Set bit n */
static uint32_t set_bit(uint32_t x, int n) { return x | (1u << n); }
/* Clear bit n */
static uint32_t clear_bit(uint32_t x, int n) { return x & ~(1u << n); }
/* Toggle bit n */
static uint32_t toggle_bit(uint32_t x, int n) { return x ^ (1u << n); }
/* Test bit n */
static int test_bit(uint32_t x, int n) { return !!(x & (1u << n)); }
/* Isolate lowest set bit */
static uint32_t lsb(uint32_t x) { return x & (-x); }
/* Turn off lowest set bit */
static uint32_t clear_lsb(uint32_t x) { return x & (x - 1); }
/* Population count (Brian Kernighan) */
static int popcount(uint32_t x) {
  int c = 0;
  while (x) {
    x &= x - 1;
    c++;
  }
  return c;
}
/* Check power of two */
static int is_pow2(uint32_t x) { return x && !(x & (x - 1)); }
/* Next power of two */
static uint32_t next_pow2(uint32_t x) {
  if (!x)
    return 1;
  x--;
  x |= x >> 1;
  x |= x >> 2;
  x |= x >> 4;
  x |= x >> 8;
  x |= x >> 16;
  return x + 1;
}
/* Swap without temp */
static void swap_bits(uint32_t *a, uint32_t *b) {
  *a ^= *b;
  *b ^= *a;
  *a ^= *b;
}
/* Absolute value without branch */
static int32_t abs_no_branch(int32_t x) {
  int32_t mask = x >> 31;
  return (x + mask) ^ mask;
}

int main(void) {
  uint32_t v = 0b00001010;
  printf("v          = 0x%08X\n", v);
  printf("set bit 0  = 0x%08X\n", set_bit(v, 0));
  printf("clear bit 1= 0x%08X\n", clear_bit(v, 1));
  printf("toggle bit 3=0x%08X\n", toggle_bit(v, 3));
  printf("test bit 1 = %d\n", test_bit(v, 1));
  printf("lsb        = 0x%08X\n", lsb(v));
  printf("popcount   = %d\n", popcount(v));
  printf("is_pow2(8) = %d\n", is_pow2(8));
  printf("next_pow2(5)=%u\n", next_pow2(5));
  printf("abs(-7)    = %d\n", abs_no_branch(-7));
  uint32_t a = 3, b = 5;
  swap_bits(&a, &b);
  printf("swap(3,5)  → a=%u b=%u\n", a, b);
  return 0;
}
