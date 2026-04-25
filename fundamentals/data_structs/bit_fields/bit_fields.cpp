#include <bitset>
#include <cstdint>
#include <iostream>

// Hardware register modeled using bit-fields
struct UartCtrl {
  uint8_t enable : 1;
  uint8_t mode : 2;
  uint8_t irq_en : 1;
  uint8_t reserved : 4;
};

union UartCtrlReg {
  UartCtrl fields;
  uint8_t raw;
};

struct [[gnu::packed]] UartStatus {
  uint16_t rx_ready : 1;
  uint16_t tx_empty : 1;
  uint16_t parity_err : 1;
  uint16_t frame_err : 1;
  uint16_t overflow : 1;
  uint16_t reserved : 11;
};

int main() {
  UartCtrlReg ctrl{};
  ctrl.fields.enable = 1;
  ctrl.fields.mode = 2; // TX
  ctrl.fields.irq_en = 1;
  std::cout << "CTRL raw=0x" << std::hex << (int)ctrl.raw
            << " enable=" << ctrl.fields.enable << " mode=" << ctrl.fields.mode
            << " irq=" << ctrl.fields.irq_en << "\n";

  UartStatus status{};
  status.tx_empty = 1;
  status.rx_ready = 1;
  std::cout << "STATUS rx=" << status.rx_ready
            << " tx_empty=" << status.tx_empty
            << " parity_err=" << status.parity_err << "\n";

  std::cout << "sizeof UartCtrl=" << sizeof(UartCtrl) << " byte(s)\n";
  std::cout << "sizeof UartStatus=" << sizeof(UartStatus) << " byte(s)\n";
  return 0;
}
