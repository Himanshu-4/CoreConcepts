#include <array>
#include <iostream>
#include <memory>
#include <string>

class Trie {
  static constexpr int A = 26;
  struct Node {
    std::array<std::unique_ptr<Node>, A> ch{};
    bool is_end{false};
  };
  std::unique_ptr<Node> root_{std::make_unique<Node>()};

public:
  void insert(const std::string &w) {
    Node *cur = root_.get();
    for (char c : w) {
      int i = c - 'a';
      if (!cur->ch[i])
        cur->ch[i] = std::make_unique<Node>();
      cur = cur->ch[i].get();
    }
    cur->is_end = true;
  }
  bool search(const std::string &w) const {
    Node *cur = root_.get();
    for (char c : w) {
      int i = c - 'a';
      if (!cur->ch[i])
        return false;
      cur = cur->ch[i].get();
    }
    return cur->is_end;
  }
  bool starts_with(const std::string &p) const {
    Node *cur = root_.get();
    for (char c : p) {
      int i = c - 'a';
      if (!cur->ch[i])
        return false;
      cur = cur->ch[i].get();
    }
    return true;
  }
};

int main() {
  Trie t;
  for (auto &w : {"apple", "app", "apply", "apt", "bat"})
    t.insert(w);
  std::cout << "search 'app':    " << t.search("app") << "\n";
  std::cout << "search 'ap':     " << t.search("ap") << "\n";
  std::cout << "prefix 'ap':     " << t.starts_with("ap") << "\n";
  std::cout << "prefix 'cat':    " << t.starts_with("cat") << "\n";
  return 0;
}
