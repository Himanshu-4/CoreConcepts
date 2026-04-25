#include <iostream>
#include <stack>
#include <vector>

void dfs_iterative(const std::vector<std::vector<int>> &g, int src) {
  std::vector<bool> visited(g.size(), false);
  std::stack<int> stk;
  stk.push(src);
  std::cout << "DFS from " << src << ": ";
  while (!stk.empty()) {
    int u = stk.top();
    stk.pop();
    if (visited[u])
      continue;
    visited[u] = true;
    std::cout << u << " ";
    for (auto it = g[u].rbegin(); it != g[u].rend(); ++it)
      if (!visited[*it])
        stk.push(*it);
  }
  std::cout << "\n";
}

int main() {
  std::vector<std::vector<int>> g(6);
  auto edge = [&](int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
  };
  edge(0, 1);
  edge(0, 2);
  edge(1, 3);
  edge(2, 4);
  edge(3, 5);
  dfs_iterative(g, 0);
  return 0;
}
