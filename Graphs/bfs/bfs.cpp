#include <iostream>
#include <queue>
#include <vector>

void bfs(const std::vector<std::vector<int>> &g, int src) {
  std::vector<bool> visited(g.size(), false);
  std::queue<int> q;
  visited[src] = true;
  q.push(src);
  std::cout << "BFS from " << src << ": ";
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    std::cout << u << " ";
    for (int w : g[u])
      if (!visited[w]) {
        visited[w] = true;
        q.push(w);
      }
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
  bfs(g, 0);
  return 0;
}
