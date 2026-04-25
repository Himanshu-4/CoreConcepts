#include <iostream>
#include <vector>

class AdjList {
  std::vector<std::vector<int>> adj_;
  bool directed_;

public:
  AdjList(int v, bool directed = false) : adj_(v), directed_(directed) {}
  void add_edge(int u, int v) {
    adj_[u].push_back(v);
    if (!directed_)
      adj_[v].push_back(u);
  }
  void print() const {
    for (int u = 0; u < (int)adj_.size(); u++) {
      std::cout << u << ": ";
      for (int v : adj_[u])
        std::cout << v << " ";
      std::cout << "\n";
    }
  }
  const std::vector<int> &neighbors(int u) const { return adj_[u]; }
  int vertices() const { return (int)adj_.size(); }
};

int main() {
  AdjList g(6);
  g.add_edge(0, 1);
  g.add_edge(0, 2);
  g.add_edge(1, 3);
  g.add_edge(2, 4);
  g.add_edge(3, 5);
  g.add_edge(4, 5);
  g.print();
  return 0;
}
