// Source: https://en.wikipedia.org/wiki/Fixed-point_arithmetic
#include <stdint.h>
#include <stdio.h>

/* Q16.16 fixed-point: 16 integer bits, 16 fractional bits */
#define FRAC_BITS 16
#define SCALE (1 << FRAC_BITS)

typedef int32_t q16_t; /* Q16.16 */
typedef int64_t q64_t; /* intermediate for multiply */

static q16_t fp_from_float(float f) { return (q16_t)(f * SCALE); }
static float fp_to_float(q16_t x) { return (float)x / SCALE; }
static q16_t fp_add(q16_t a, q16_t b) { return a + b; }
static q16_t fp_sub(q16_t a, q16_t b) { return a - b; }
static q16_t fp_mul(q16_t a, q16_t b) {
  return (q16_t)(((q64_t)a * b) >> FRAC_BITS);
}
static q16_t fp_div(q16_t a, q16_t b) {
  return (q16_t)(((q64_t)a << FRAC_BITS) / b);
}

int main(void) {
  q16_t a = fp_from_float(3.14f);
  q16_t b = fp_from_float(2.0f);

  printf("a     = %.5f (raw 0x%08X)\n", fp_to_float(a), a);
  printf("b     = %.5f (raw 0x%08X)\n", fp_to_float(b), b);
  printf("a + b = %.5f\n", fp_to_float(fp_add(a, b)));
  printf("a - b = %.5f\n", fp_to_float(fp_sub(a, b)));
  printf("a * b = %.5f\n", fp_to_float(fp_mul(a, b)));
  printf("a / b = %.5f\n", fp_to_float(fp_div(a, b)));
  return 0;
}
