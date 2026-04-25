#include <stdint.h>
#include <stdio.h>

/* Hardware register simulation using bit-fields */
typedef struct {
  uint8_t enable : 1;
  uint8_t mode : 2; /* 0=off 1=rx 2=tx 3=rxtx */
  uint8_t irq_en : 1;
  uint8_t reserved : 4;
} uart_ctrl_reg_t;

/* Packed status register */
typedef struct __attribute__((packed)) {
  uint16_t rx_ready : 1;
  uint16_t tx_empty : 1;
  uint16_t parity_err : 1;
  uint16_t frame_err : 1;
  uint16_t overflow : 1;
  uint16_t reserved : 11;
} uart_status_reg_t;

/* Union to access both field-level and raw uint8_t value */
typedef union {
  uart_ctrl_reg_t fields;
  uint8_t raw;
} uart_ctrl_u;

static void print_ctrl(const uart_ctrl_u *u) {
  printf("CTRL raw=0x%02X | enable=%u mode=%u irq_en=%u\n", u->raw,
         u->fields.enable, u->fields.mode, u->fields.irq_en);
}

int main(void) {
  uart_ctrl_u ctrl = {.raw = 0};

  ctrl.fields.enable = 1;
  ctrl.fields.mode = 2; /* TX mode */
  ctrl.fields.irq_en = 1;
  print_ctrl(&ctrl);

  /* Simulate reading a status register */
  uart_status_reg_t status = {0};
  status.tx_empty = 1;
  status.rx_ready = 1;
  printf("STATUS: rx_ready=%u tx_empty=%u parity_err=%u\n", status.rx_ready,
         status.tx_empty, status.parity_err);

  printf("sizeof uart_ctrl_reg_t = %zu byte(s)\n", sizeof(uart_ctrl_reg_t));
  printf("sizeof uart_status_reg_t = %zu byte(s)\n", sizeof(uart_status_reg_t));
  return 0;
}
