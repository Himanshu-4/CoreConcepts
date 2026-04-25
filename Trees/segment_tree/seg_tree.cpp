#include <iostream>
#include <stdexcept>
#include <vector>

class SegTree {
  std::vector<int> tree_;
  int n_;
  void build(const std::vector<int> &a, int node, int l, int r) {
    if (l == r) {
      tree_[node] = a[l];
      return;
    }
    int m = (l + r) / 2;
    build(a, 2 * node, l, m);
    build(a, 2 * node + 1, m + 1, r);
    tree_[node] = tree_[2 * node] + tree_[2 * node + 1];
  }
  void update(int node, int l, int r, int idx, int val) {
    if (l == r) {
      tree_[node] = val;
      return;
    }
    int m = (l + r) / 2;
    if (idx <= m)
      update(2 * node, l, m, idx, val);
    else
      update(2 * node + 1, m + 1, r, idx, val);
    tree_[node] = tree_[2 * node] + tree_[2 * node + 1];
  }
  int query(int node, int l, int r, int ql, int qr) const {
    if (qr < l || r < ql)
      return 0;
    if (ql <= l && r <= qr)
      return tree_[node];
    int m = (l + r) / 2;
    return query(2 * node, l, m, ql, qr) +
           query(2 * node + 1, m + 1, r, ql, qr);
  }

public:
  explicit SegTree(const std::vector<int> &a)
      : tree_(4 * a.size(), 0), n_(a.size()) {
    build(a, 1, 0, n_ - 1);
  }
  void update(int idx, int val) { update(1, 0, n_ - 1, idx, val); }
  int query(int ql, int qr) const { return query(1, 0, n_ - 1, ql, qr); }
};

int main() {
  std::vector<int> a = {1, 3, 5, 7, 9, 11};
  SegTree st(a);
  std::cout << "sum [1,3] = " << st.query(1, 3) << "\n";
  std::cout << "sum [0,5] = " << st.query(0, 5) << "\n";
  st.update(1, 10);
  std::cout << "after update idx1=10, [1,3] = " << st.query(1, 3) << "\n";
  return 0;
}
