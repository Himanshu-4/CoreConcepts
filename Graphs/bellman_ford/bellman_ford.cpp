#include <iostream>
#include <limits>
#include <tuple>
#include <vector>

struct Edge {
  int u, v, w;
};

std::vector<int> bellman_ford(int n, const std::vector<Edge> &edges, int src,
                              bool &neg_cycle) {
  const int INF = std::numeric_limits<int>::max() / 2;
  std::vector<int> dist(n, INF);
  dist[src] = 0;
  for (int i = 0; i < n - 1; i++)
    for (auto &e : edges)
      if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v])
        dist[e.v] = dist[e.u] + e.w;
  neg_cycle = false;
  for (auto &e : edges)
    if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v])
      neg_cycle = true;
  return dist;
}

int main() {
  std::vector<Edge> edges = {{0, 1, 4},  {0, 2, 5}, {1, 3, 3},
                             {2, 1, -2}, {2, 3, 2}, {3, 4, 1}};
  bool neg;
  auto d = bellman_ford(5, edges, 0, neg);
  for (int i = 0; i < (int)d.size(); i++)
    std::cout << "  to " << i << ": " << d[i] << "\n";
  if (neg)
    std::cout << "  ** negative cycle detected **\n";
  return 0;
}
