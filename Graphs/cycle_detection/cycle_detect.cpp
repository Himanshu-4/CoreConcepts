#include <iostream>
#include <vector>

// Directed cycle via DFS coloring
bool has_cycle_directed(const std::vector<std::vector<int>> &g) {
  int n = g.size();
  std::vector<int> color(n, 0); // 0=white,1=gray,2=black
  std::function<bool(int)> dfs = [&](int u) -> bool {
    color[u] = 1;
    for (int w : g[u]) {
      if (color[w] == 1)
        return true;
      if (color[w] == 0 && dfs(w))
        return true;
    }
    color[u] = 2;
    return false;
  };
  for (int i = 0; i < n; i++)
    if (!color[i] && dfs(i))
      return true;
  return false;
}

// Undirected cycle via union-find
struct UF {
  std::vector<int> p;
  UF(int n) : p(n) { std::iota(p.begin(), p.end(), 0); }
  int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
  bool unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b)
      return false;
    p[a] = b;
    return true;
  }
};
bool has_cycle_undirected(int n,
                          const std::vector<std::pair<int, int>> &edges) {
  UF uf(n);
  for (auto [u, v] : edges)
    if (!uf.unite(u, v))
      return true;
  return false;
}

int main() {
  std::vector<std::vector<int>> dg(4);
  dg[0] = {1};
  dg[1] = {2};
  dg[2] = {0}; // directed cycle
  std::cout << "directed cycle: " << has_cycle_directed(dg) << "\n";

  std::vector<std::pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 3}, {3, 1}};
  std::cout << "undirected cycle: " << has_cycle_undirected(4, edges) << "\n";
  return 0;
}
