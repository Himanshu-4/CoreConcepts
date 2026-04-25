// Source: https://en.wikipedia.org/wiki/Red%E2%80%93black_tree
// Left-leaning Red-Black tree — C++ version
#include <iostream>
#include <memory>

class LLRB {
  enum Color { RED, BLACK };
  struct Node {
    int data;
    Color color;
    std::unique_ptr<Node> left, right;
    Node(int d) : data(d), color(RED) {}
  };
  std::unique_ptr<Node> root_;

  static bool is_red(Node *n) { return n && n->color == RED; }

  static std::unique_ptr<Node> rot_left(std::unique_ptr<Node> h) {
    auto x = std::move(h->right);
    h->right = std::move(x->left);
    x->color = h->color;
    h->color = RED;
    x->left = std::move(h);
    return x;
  }
  static std::unique_ptr<Node> rot_right(std::unique_ptr<Node> h) {
    auto x = std::move(h->left);
    h->left = std::move(x->right);
    x->color = h->color;
    h->color = RED;
    x->right = std::move(h);
    return x;
  }
  static void flip(Node *h) {
    auto flip_c = [](Color c) { return c == RED ? BLACK : RED; };
    h->color = flip_c(h->color);
    h->left->color = flip_c(h->left->color);
    h->right->color = flip_c(h->right->color);
  }
  static std::unique_ptr<Node> insert(std::unique_ptr<Node> h, int d) {
    if (!h)
      return std::make_unique<Node>(d);
    if (d < h->data)
      h->left = insert(std::move(h->left), d);
    else if (d > h->data)
      h->right = insert(std::move(h->right), d);
    if (is_red(h->right.get()) && !is_red(h->left.get()))
      h = rot_left(std::move(h));
    if (is_red(h->left.get()) && is_red(h->left->left.get()))
      h = rot_right(std::move(h));
    if (is_red(h->left.get()) && is_red(h->right.get()))
      flip(h.get());
    return h;
  }
  static bool search(Node *h, int d) {
    while (h) {
      if (d == h->data)
        return true;
      h = (d < h->data) ? h->left.get() : h->right.get();
    }
    return false;
  }
  static void inorder(Node *h) {
    if (!h)
      return;
    inorder(h->left.get());
    std::cout << h->data << "(" << (h->color == RED ? "R" : "B") << ") ";
    inorder(h->right.get());
  }

public:
  void insert(int d) {
    root_ = insert(std::move(root_), d);
    root_->color = BLACK;
  }
  bool search(int d) const { return search(root_.get(), d); }
  void inorder() const {
    inorder(root_.get());
    std::cout << "\n";
  }
};

int main() {
  LLRB tree;
  for (int v : {5, 3, 7, 1, 4, 6, 8, 2})
    tree.insert(v);
  std::cout << "Inorder: ";
  tree.inorder();
  std::cout << "Search 4: " << tree.search(4) << "\n";
  std::cout << "Search 9: " << tree.search(9) << "\n";
  return 0;
}
