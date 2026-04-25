#include <array>
#include <functional>
#include <iostream>

template <typename T, size_t CAP = 64> class HashSet {
  enum SlotState { EMPTY, OCCUPIED, DELETED };
  struct Slot {
    T val;
    SlotState state{EMPTY};
  };
  std::array<Slot, CAP> table_{};
  std::hash<T> hasher_;
  size_t count_{0};

  size_t idx(const T &v) const { return hasher_(v) % CAP; }

public:
  bool insert(const T &v) {
    size_t i = idx(v), start = i;
    do {
      if (table_[i].state == EMPTY || table_[i].state == DELETED) {
        table_[i] = {v, OCCUPIED};
        count_++;
        return true;
      }
      if (table_[i].val == v)
        return false;
      i = (i + 1) % CAP;
    } while (i != start);
    return false;
  }
  bool contains(const T &v) const {
    size_t i = idx(v), start = i;
    do {
      if (table_[i].state == EMPTY)
        return false;
      if (table_[i].state == OCCUPIED && table_[i].val == v)
        return true;
      i = (i + 1) % CAP;
    } while (i != start);
    return false;
  }
  bool erase(const T &v) {
    size_t i = idx(v), start = i;
    do {
      if (table_[i].state == EMPTY)
        return false;
      if (table_[i].state == OCCUPIED && table_[i].val == v) {
        table_[i].state = DELETED;
        count_--;
        return true;
      }
      i = (i + 1) % CAP;
    } while (i != start);
    return false;
  }
  size_t size() const { return count_; }
};

int main() {
  HashSet<int> s;
  s.insert(5);
  s.insert(10);
  s.insert(15);
  std::cout << "contains 10: " << s.contains(10) << "\n";
  std::cout << "contains 7:  " << s.contains(7) << "\n";
  s.erase(10);
  std::cout << "after erase 10: " << s.contains(10) << "\n";
  std::cout << "size: " << s.size() << "\n";
  return 0;
}
