#include <array>
#include <functional>
#include <iostream>
#include <list>
#include <utility>

template <size_t BUCKETS = 16> class OpenAddrTable {
  enum State { EMPTY, OCCUPIED, DELETED };
  struct Slot {
    int key, val;
    State state{EMPTY};
  };
  std::array<Slot, BUCKETS> table_{};
  size_t count_{0};
  size_t hash(int k) const { return (unsigned)k * 2654435761u % BUCKETS; }

public:
  bool insert(int k, int v) {
    size_t i = hash(k), start = i;
    do {
      if (table_[i].state != OCCUPIED) {
        table_[i] = {k, v, OCCUPIED};
        count_++;
        return true;
      }
      if (table_[i].key == k) {
        table_[i].val = v;
        return true;
      }
      i = (i + 1) % BUCKETS;
    } while (i != start);
    return false;
  }
  std::optional<int> get(int k) const {
    size_t i = hash(k), start = i;
    do {
      if (table_[i].state == EMPTY)
        return std::nullopt;
      if (table_[i].state == OCCUPIED && table_[i].key == k)
        return table_[i].val;
      i = (i + 1) % BUCKETS;
    } while (i != start);
    return std::nullopt;
  }
  bool remove(int k) {
    size_t i = hash(k), start = i;
    do {
      if (table_[i].state == EMPTY)
        return false;
      if (table_[i].state == OCCUPIED && table_[i].key == k) {
        table_[i].state = DELETED;
        count_--;
        return true;
      }
      i = (i + 1) % BUCKETS;
    } while (i != start);
    return false;
  }
};

int main() {
  OpenAddrTable<> t;
  t.insert(1, 100);
  t.insert(17, 200);
  t.insert(3, 300);
  std::cout << "get(1)  → " << (t.get(1) ? *t.get(1) : -1) << "\n";
  std::cout << "get(17) → " << (t.get(17) ? *t.get(17) : -1) << "\n";
  t.remove(1);
  std::cout << "get(17) after remove(1) → " << (t.get(17) ? *t.get(17) : -1)
            << "\n";
  return 0;
}
