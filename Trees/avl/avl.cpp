#include <algorithm>
#include <iostream>
#include <memory>

template <typename T> class AVL {
  struct Node {
    T data;
    int h{1};
    std::unique_ptr<Node> left, right;
  };
  std::unique_ptr<Node> root_;

  static int ht(Node *n) { return n ? n->h : 0; }
  static int bf(Node *n) {
    return n ? ht(n->left.get()) - ht(n->right.get()) : 0;
  }
  static void upd(Node *n) {
    n->h = 1 + std::max(ht(n->left.get()), ht(n->right.get()));
  }

  static std::unique_ptr<Node> rot_r(std::unique_ptr<Node> y) {
    auto x = std::move(y->left);
    y->left = std::move(x->right);
    upd(y.get());
    x->right = std::move(y);
    upd(x.get());
    return x;
  }
  static std::unique_ptr<Node> rot_l(std::unique_ptr<Node> x) {
    auto y = std::move(x->right);
    x->right = std::move(y->left);
    upd(x.get());
    y->left = std::move(x);
    upd(y.get());
    return y;
  }
  static std::unique_ptr<Node> balance(std::unique_ptr<Node> n) {
    upd(n.get());
    int b = bf(n.get());
    if (b > 1) {
      if (bf(n->left.get()) < 0)
        n->left = rot_l(std::move(n->left));
      return rot_r(std::move(n));
    }
    if (b < -1) {
      if (bf(n->right.get()) > 0)
        n->right = rot_r(std::move(n->right));
      return rot_l(std::move(n));
    }
    return n;
  }
  static std::unique_ptr<Node> insert(std::unique_ptr<Node> n, const T &v) {
    if (!n) {
      auto nd = std::make_unique<Node>();
      nd->data = v;
      return nd;
    }
    if (v < n->data)
      n->left = insert(std::move(n->left), v);
    else if (v > n->data)
      n->right = insert(std::move(n->right), v);
    return balance(std::move(n));
  }
  void inorder(Node *n) const {
    if (!n)
      return;
    inorder(n->left.get());
    std::cout << n->data << "(h=" << n->h << ") ";
    inorder(n->right.get());
  }

public:
  void insert(const T &v) { root_ = insert(std::move(root_), v); }
  void inorder() const {
    inorder(root_.get());
    std::cout << "\n";
  }
  int root_bf() const { return bf(root_.get()); }
};

int main() {
  AVL<int> avl;
  for (int v : {10, 20, 30, 40, 50, 25})
    avl.insert(v);
  std::cout << "Inorder: ";
  avl.inorder();
  std::cout << "Root balance factor: " << avl.root_bf() << "\n";
  return 0;
}
