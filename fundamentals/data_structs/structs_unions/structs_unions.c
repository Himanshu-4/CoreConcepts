#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* Struct padding and alignment */
typedef struct {
  uint8_t a;
  uint32_t b; /* 3-byte padding before this */
  uint8_t c;
} padded_t;

typedef struct __attribute__((packed)) {
  uint8_t a;
  uint32_t b;
  uint8_t c;
} packed_t;

/* Tagged union — type-safe variant */
typedef enum { TYPE_INT, TYPE_FLOAT, TYPE_BYTES } val_type_t;

typedef struct {
  val_type_t type;
  union {
    int32_t i;
    float f;
    uint8_t bytes[4];
  } val;
} tagged_u;

static void print_tagged(const tagged_u *t) {
  switch (t->type) {
  case TYPE_INT:
    printf("int   = %d\n", t->val.i);
    break;
  case TYPE_FLOAT:
    printf("float = %.3f\n", t->val.f);
    break;
  case TYPE_BYTES:
    printf("bytes = %02X %02X %02X %02X\n", t->val.bytes[0], t->val.bytes[1],
           t->val.bytes[2], t->val.bytes[3]);
    break;
  }
}

/* Flexible array member (C99) */
typedef struct {
  size_t count;
  uint8_t data[]; /* flexible member — must be last */
} blob_t;

int main(void) {
  printf("sizeof(padded_t) = %zu\n", sizeof(padded_t));
  printf("sizeof(packed_t) = %zu\n", sizeof(packed_t));

  tagged_u t1 = {.type = TYPE_INT, .val.i = -42};
  tagged_u t2 = {.type = TYPE_FLOAT, .val.f = 3.14f};
  tagged_u t3 = {.type = TYPE_BYTES, .val.bytes = {0xDE, 0xAD, 0xBE, 0xEF}};
  print_tagged(&t1);
  print_tagged(&t2);
  print_tagged(&t3);

  /* Endianness probe via union */
  union {
    uint32_t u;
    uint8_t b[4];
  } endian = {.u = 0x01020304};
  printf("Byte order: %s-endian\n", endian.b[0] == 0x01 ? "big" : "little");
  return 0;
}
