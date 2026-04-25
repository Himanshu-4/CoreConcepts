#include <iostream>
#include <numeric>
#include <vector>

struct UF {
  std::vector<int> p, rank_;
  UF(int n) : p(n), rank_(n, 0) { std::iota(p.begin(), p.end(), 0); }
  int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
  void unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b)
      return;
    if (rank_[a] < rank_[b])
      std::swap(a, b);
    p[b] = a;
    if (rank_[a] == rank_[b])
      rank_[a]++;
  }
  int count() {
    int c = 0;
    for (int i = 0; i < (int)p.size(); i++)
      if (find(i) == i)
        c++;
    return c;
  }
};

int main() {
  int n = 7;
  UF uf(n);
  uf.unite(0, 1);
  uf.unite(1, 2); // component 1
  uf.unite(3, 4); // component 2
  // 5,6 isolated → components 3,4
  std::cout << "connected components: " << uf.count() << "\n";
  return 0;
}
