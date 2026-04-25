#include <array>
#include <cstring>
#include <iostream>
#include <stdexcept>

template <size_t BLOCK_SIZE, size_t BLOCK_COUNT> class MemPool {
  alignas(alignof(std::max_align_t))
      std::array<std::array<uint8_t, BLOCK_SIZE>, BLOCK_COUNT> storage_{};
  std::array<bool, BLOCK_COUNT> used_{};
  size_t free_count_{BLOCK_COUNT};

public:
  MemPool() { used_.fill(false); }

  void *alloc() {
    for (size_t i = 0; i < BLOCK_COUNT; i++) {
      if (!used_[i]) {
        used_[i] = true;
        free_count_--;
        return storage_[i].data();
      }
    }
    return nullptr;
  }
  bool free(void *ptr) {
    for (size_t i = 0; i < BLOCK_COUNT; i++) {
      if (storage_[i].data() == ptr) {
        if (!used_[i])
          return false; // double free
        used_[i] = false;
        storage_[i].fill(0);
        free_count_++;
        return true;
      }
    }
    return false;
  }
  size_t free_count() const { return free_count_; }
};

int main() {
  MemPool<32, 16> pool;
  std::cout << "free: " << pool.free_count() << "\n";

  void *a = pool.alloc();
  void *b = pool.alloc();
  std::cout << "after 2 allocs, free: " << pool.free_count() << "\n";
  pool.free(a);
  std::cout << "after free a, free: " << pool.free_count() << "\n";
  void *c = pool.alloc();
  (void)b;
  (void)c;
  std::cout << "after re-alloc, free: " << pool.free_count() << "\n";
  return 0;
}
