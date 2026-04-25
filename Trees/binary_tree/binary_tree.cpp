#include <functional>
#include <iostream>
#include <memory>
#include <queue>

template <typename T> class BinaryTree {
  struct Node {
    T data;
    std::unique_ptr<Node> left, right;
  };
  std::unique_ptr<Node> root_;

  static std::unique_ptr<Node> make(const T &v) {
    auto n = std::make_unique<Node>();
    n->data = v;
    return n;
  }

  void insert_bfs(const T &v) {
    if (!root_) {
      root_ = make(v);
      return;
    }
    std::queue<Node *> q;
    q.push(root_.get());
    while (!q.empty()) {
      auto *cur = q.front();
      q.pop();
      if (!cur->left) {
        cur->left = make(v);
        return;
      } else
        q.push(cur->left.get());
      if (!cur->right) {
        cur->right = make(v);
        return;
      } else
        q.push(cur->right.get());
    }
  }
  void pre(Node *n) const {
    if (!n)
      return;
    std::cout << n->data << " ";
    pre(n->left.get());
    pre(n->right.get());
  }
  void in(Node *n) const {
    if (!n)
      return;
    in(n->left.get());
    std::cout << n->data << " ";
    in(n->right.get());
  }
  void post(Node *n) const {
    if (!n)
      return;
    post(n->left.get());
    post(n->right.get());
    std::cout << n->data << " ";
  }

public:
  void insert(const T &v) { insert_bfs(v); }
  void preorder() const {
    pre(root_.get());
    std::cout << "\n";
  }
  void inorder() const {
    in(root_.get());
    std::cout << "\n";
  }
  void postorder() const {
    post(root_.get());
    std::cout << "\n";
  }
  void level_order() const {
    if (!root_)
      return;
    std::queue<Node *> q;
    q.push(root_.get());
    while (!q.empty()) {
      auto *c = q.front();
      q.pop();
      std::cout << c->data << " ";
      if (c->left)
        q.push(c->left.get());
      if (c->right)
        q.push(c->right.get());
    }
    std::cout << "\n";
  }
};

int main() {
  BinaryTree<int> bt;
  for (int i = 1; i <= 7; i++)
    bt.insert(i);
  std::cout << "Preorder:    ";
  bt.preorder();
  std::cout << "Inorder:     ";
  bt.inorder();
  std::cout << "Postorder:   ";
  bt.postorder();
  std::cout << "Level-order: ";
  bt.level_order();
  return 0;
}
