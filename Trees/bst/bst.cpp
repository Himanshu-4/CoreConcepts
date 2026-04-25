#include <iostream>
#include <memory>

template <typename T> class BST {
  struct Node {
    T data;
    std::unique_ptr<Node> left, right;
  };
  std::unique_ptr<Node> root_;

  std::unique_ptr<Node> insert(std::unique_ptr<Node> n, const T &v) {
    if (!n) {
      auto nd = std::make_unique<Node>();
      nd->data = v;
      return nd;
    }
    if (v < n->data)
      n->left = insert(std::move(n->left), v);
    else if (v > n->data)
      n->right = insert(std::move(n->right), v);
    return n;
  }
  bool search(Node *n, const T &v) const {
    if (!n)
      return false;
    if (v == n->data)
      return true;
    return (v < n->data) ? search(n->left.get(), v) : search(n->right.get(), v);
  }
  void inorder(Node *n) const {
    if (!n)
      return;
    inorder(n->left.get());
    std::cout << n->data << " ";
    inorder(n->right.get());
  }

public:
  void insert(const T &v) { root_ = insert(std::move(root_), v); }
  bool search(const T &v) const { return search(root_.get(), v); }
  void inorder() const {
    inorder(root_.get());
    std::cout << "\n";
  }
};

int main() {
  BST<int> bst;
  for (int v : {5, 3, 7, 1, 4, 6, 8})
    bst.insert(v);
  std::cout << "Inorder: ";
  bst.inorder();
  std::cout << "Search 4: " << bst.search(4) << "\n";
  std::cout << "Search 9: " << bst.search(9) << "\n";
  return 0;
}
