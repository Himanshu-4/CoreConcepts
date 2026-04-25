#include <array>
#include <functional>
#include <iostream>
#include <list>
#include <optional>

template <typename K, typename V, size_t BUCKETS = 16> class SepChain {
  using Pair = std::pair<K, V>;
  std::array<std::list<Pair>, BUCKETS> table_;
  std::hash<K> hasher_;
  size_t count_{0};
  size_t idx(const K &k) const { return hasher_(k) % BUCKETS; }

public:
  void insert(const K &k, const V &v) {
    auto &b = table_[idx(k)];
    for (auto &p : b) {
      if (p.first == k) {
        p.second = v;
        return;
      }
    }
    b.emplace_back(k, v);
    count_++;
  }
  std::optional<V> get(const K &k) const {
    for (const auto &p : table_[idx(k)])
      if (p.first == k)
        return p.second;
    return std::nullopt;
  }
  bool remove(const K &k) {
    auto &b = table_[idx(k)];
    for (auto it = b.begin(); it != b.end(); ++it) {
      if (it->first == k) {
        b.erase(it);
        count_--;
        return true;
      }
    }
    return false;
  }
  size_t size() const { return count_; }
};

int main() {
  SepChain<int, int> t;
  t.insert(1, 100);
  t.insert(17, 200);
  t.insert(1, 999);
  std::cout << "get(1)  → " << (t.get(1) ? *t.get(1) : -1) << "\n";
  std::cout << "get(17) → " << (t.get(17) ? *t.get(17) : -1) << "\n";
  t.remove(17);
  std::cout << "get(17) after remove → " << (t.get(17) ? "found" : "not found")
            << "\n";
  return 0;
}
