#include <array>
#include <functional>
#include <iostream>
#include <list>
#include <optional>
#include <string>

template <typename K, typename V, size_t BUCKETS = 64> class HashMap {
  using Pair = std::pair<K, V>;
  std::array<std::list<Pair>, BUCKETS> table_;
  std::hash<K> hasher_;
  size_t count_{0};

  size_t idx(const K &k) const { return hasher_(k) % BUCKETS; }

public:
  void set(const K &k, const V &v) {
    auto &bucket = table_[idx(k)];
    for (auto &p : bucket) {
      if (p.first == k) {
        p.second = v;
        return;
      }
    }
    bucket.emplace_back(k, v);
    count_++;
  }
  std::optional<V> get(const K &k) const {
    for (const auto &p : table_[idx(k)])
      if (p.first == k)
        return p.second;
    return std::nullopt;
  }
  bool erase(const K &k) {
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
  HashMap<std::string, int> m;
  m.set("alpha", 1);
  m.set("beta", 2);
  m.set("gamma", 3);
  m.set("alpha", 99); // update

  if (auto v = m.get("alpha"))
    std::cout << "alpha → " << *v << "\n";
  if (auto v = m.get("beta"))
    std::cout << "beta  → " << *v << "\n";
  if (!m.get("delta"))
    std::cout << "delta → not found\n";
  m.erase("beta");
  std::cout << "size after erase: " << m.size() << "\n";
  return 0;
}
