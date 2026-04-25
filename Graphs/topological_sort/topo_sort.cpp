#include <iostream>
#include <queue>
#include <vector>

std::vector<int> topo_sort(const std::vector<std::vector<int>> &g) {
  int n = (int)g.size();
  std::vector<int> in_deg(n, 0);
  for (int u = 0; u < n; u++)
    for (int w : g[u])
      in_deg[w]++;
  std::queue<int> q;
  for (int i = 0; i < n; i++)
    if (!in_deg[i])
      q.push(i);
  std::vector<int> order;
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    order.push_back(u);
    for (int w : g[u])
      if (--in_deg[w] == 0)
        q.push(w);
  }
  return order;
}

int main() {
  std::vector<std::vector<int>> g(6);
  g[5] = {2, 0};
  g[4] = {0, 1};
  g[2] = {3};
  g[3] = {1};
  auto order = topo_sort(g);
  std::cout << "Topological order: ";
  for (int v : order)
    std::cout << v << " ";
  std::cout << "\n";
  return 0;
}
