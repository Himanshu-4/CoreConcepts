#include <iostream>
#include <vector>

class AdjMatrix {
  std::vector<std::vector<int>> mat_;
  bool directed_;

public:
  AdjMatrix(int v, bool directed = false)
      : mat_(v, std::vector<int>(v, 0)), directed_(directed) {}
  void add_edge(int u, int v, int w = 1) {
    mat_[u][v] = w;
    if (!directed_)
      mat_[v][u] = w;
  }
  int weight(int u, int v) const { return mat_[u][v]; }
  void print() const {
    for (auto &row : mat_) {
      for (int w : row)
        std::cout << w << " ";
      std::cout << "\n";
    }
  }
};

int main() {
  AdjMatrix g(5);
  g.add_edge(0, 1);
  g.add_edge(0, 2);
  g.add_edge(1, 3);
  g.add_edge(2, 4);
  g.print();
  return 0;
}
