#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>

enum class BufState { Free, InUse, Ready };

template <size_t DATA_MAX, size_t POOL_SIZE> class BufDescPool {
  struct BufDesc {
    std::array<uint8_t, DATA_MAX> data{};
    size_t len{0};
    BufState state{BufState::Free};
    uint16_t tag{0};
  };
  std::array<BufDesc, POOL_SIZE> pool_{};
  size_t free_count_{POOL_SIZE};

public:
  BufDesc *acquire() {
    for (auto &bd : pool_) {
      if (bd.state == BufState::Free) {
        bd.state = BufState::InUse;
        free_count_--;
        return &bd;
      }
    }
    return nullptr;
  }
  bool release(BufDesc *bd) {
    if (!bd || bd < pool_.data() || bd >= pool_.data() + POOL_SIZE)
      return false;
    bd->data.fill(0);
    bd->len = 0;
    bd->tag = 0;
    bd->state = BufState::Free;
    free_count_++;
    return true;
  }
  size_t free_count() const { return free_count_; }
};

int main() {
  BufDescPool<64, 8> pool;
  std::cout << "free: " << pool.free_count() << "\n";

  auto *bd1 = pool.acquire();
  auto *bd2 = pool.acquire();
  const char *msg = "hello embedded";
  std::memcpy(bd1->data.data(), msg, std::strlen(msg));
  bd1->len = std::strlen(msg);
  bd1->tag = 0x0001;
  bd1->state = BufState::Ready;

  std::cout << "free after 2 acquires: " << pool.free_count() << "\n";
  std::cout << "bd1 data: '" << reinterpret_cast<char *>(bd1->data.data())
            << "'\n";

  pool.release(bd1);
  pool.release(bd2);
  std::cout << "free after 2 releases: " << pool.free_count() << "\n";
  return 0;
}
