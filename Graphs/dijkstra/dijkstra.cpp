#include <iostream>
#include <limits>
#include <queue>
#include <vector>

using Edge = std::pair<int, int>; // {weight, vertex}

std::vector<int> dijkstra(const std::vector<std::vector<Edge>> &g, int src) {
  const int INF = std::numeric_limits<int>::max();
  std::vector<int> dist(g.size(), INF);
  std::priority_queue<Edge, std::vector<Edge>, std::greater<Edge>> pq;
  dist[src] = 0;
  pq.push({0, src});
  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d > dist[u])
      continue;
    for (auto [w, v] : g[u])
      if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        pq.push({dist[v], v});
      }
  }
  return dist;
}

int main() {
  std::vector<std::vector<Edge>> g(5);
  auto edge = [&](int u, int v, int w) {
    g[u].push_back({w, v});
    g[v].push_back({w, u});
  };
  edge(0, 1, 4);
  edge(0, 2, 1);
  edge(2, 1, 2);
  edge(1, 3, 1);
  edge(2, 3, 5);
  edge(3, 4, 3);
  auto d = dijkstra(g, 0);
  for (int i = 0; i < (int)d.size(); i++)
    std::cout << "  to " << i << ": " << (d[i] == INT_MAX ? -1 : d[i]) << "\n";
  return 0;
}
