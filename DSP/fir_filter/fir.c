// FIR filter — direct-form, static circular buffer
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define FIR_TAPS 5

typedef struct {
  float coeff[FIR_TAPS];
  float buf[FIR_TAPS];
  size_t pos;
} fir_t;

void fir_init(fir_t *f, const float *coeff) {
  for (size_t i = 0; i < FIR_TAPS; i++)
    f->coeff[i] = coeff[i];
  memset(f->buf, 0, sizeof(f->buf));
  f->pos = 0;
}

float fir_process(fir_t *f, float sample) {
  f->buf[f->pos] = sample;
  float acc = 0.0f;
  for (size_t i = 0; i < FIR_TAPS; i++)
    acc += f->coeff[i] * f->buf[(f->pos + FIR_TAPS - i) % FIR_TAPS];
  f->pos = (f->pos + 1) % FIR_TAPS;
  return acc;
}

int main(void) {
  /* 5-tap moving average coefficients */
  float coeff[FIR_TAPS] = {0.2f, 0.2f, 0.2f, 0.2f, 0.2f};
  fir_t fir;
  fir_init(&fir, coeff);
  float signal[] = {1, 3, 5, 7, 9, 11, 13};
  for (size_t i = 0; i < 7; i++)
    printf("in=%.0f  out=%.2f\n", signal[i], fir_process(&fir, signal[i]));
  return 0;
}
