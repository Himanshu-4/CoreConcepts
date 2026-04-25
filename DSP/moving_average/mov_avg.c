// Moving average filter — embedded-friendly, no heap
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define MA_SIZE 4

typedef struct {
  float buf[MA_SIZE];
  size_t pos;
  float sum;
  size_t count;
} moving_avg_t;

void ma_init(moving_avg_t *m) { memset(m, 0, sizeof(*m)); }

float ma_update(moving_avg_t *m, float sample) {
  if (m->count < MA_SIZE) {
    m->buf[m->pos] = sample;
    m->sum += sample;
    m->count++;
  } else {
    m->sum -= m->buf[m->pos];
    m->buf[m->pos] = sample;
    m->sum += sample;
  }
  m->pos = (m->pos + 1) % MA_SIZE;
  return m->sum / (float)m->count;
}

int main(void) {
  moving_avg_t ma;
  ma_init(&ma);
  float samples[] = {2, 4, 6, 8, 10, 12};
  for (int i = 0; i < 6; i++)
    printf("in=%.0f avg=%.2f\n", samples[i], ma_update(&ma, samples[i]));
  return 0;
}
