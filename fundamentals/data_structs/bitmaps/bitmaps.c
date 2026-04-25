#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define BITMAP_BITS 128
#define WORD_BITS 32
#define BITMAP_WORDS ((BITMAP_BITS + WORD_BITS - 1) / WORD_BITS)

typedef struct {
  uint32_t words[BITMAP_WORDS];
} bitmap_t;

void bm_init(bitmap_t *bm) { memset(bm->words, 0, sizeof(bm->words)); }
void bm_set(bitmap_t *bm, unsigned bit) {
  bm->words[bit / WORD_BITS] |= (1u << (bit % WORD_BITS));
}
void bm_clear(bitmap_t *bm, unsigned bit) {
  bm->words[bit / WORD_BITS] &= ~(1u << (bit % WORD_BITS));
}
void bm_toggle(bitmap_t *bm, unsigned bit) {
  bm->words[bit / WORD_BITS] ^= (1u << (bit % WORD_BITS));
}
bool bm_test(const bitmap_t *bm, unsigned bit) {
  return !!(bm->words[bit / WORD_BITS] & (1u << (bit % WORD_BITS)));
}

/* Count set bits (population count) */
unsigned bm_popcount(const bitmap_t *bm) {
  unsigned cnt = 0;
  for (int i = 0; i < BITMAP_WORDS; i++) {
    uint32_t w = bm->words[i];
    while (w) {
      cnt += (w & 1);
      w >>= 1;
    }
  }
  return cnt;
}

/* Find first set bit, returns -1 if none */
int bm_ffs(const bitmap_t *bm) {
  for (int i = 0; i < BITMAP_WORDS; i++) {
    if (bm->words[i]) {
      uint32_t w = bm->words[i];
      int pos = 0;
      while (!(w & 1)) {
        w >>= 1;
        pos++;
      }
      return i * WORD_BITS + pos;
    }
  }
  return -1;
}

int main(void) {
  bitmap_t bm;
  bm_init(&bm);

  bm_set(&bm, 0);
  bm_set(&bm, 7);
  bm_set(&bm, 31);
  bm_set(&bm, 63);
  bm_set(&bm, 127);

  printf("bit 0: %d\n", bm_test(&bm, 0));
  printf("bit 7: %d\n", bm_test(&bm, 7));
  printf("bit 8: %d\n", bm_test(&bm, 8));
  printf("popcount: %u\n", bm_popcount(&bm));
  printf("first set bit: %d\n", bm_ffs(&bm));

  bm_clear(&bm, 0);
  printf("after clear bit 0, ffs: %d\n", bm_ffs(&bm));
  return 0;
}
