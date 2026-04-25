#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <queue>
#include <vector>

struct Pos {
  int r, c;
};
auto manhattan = [](Pos a, Pos b) {
  return std::abs(a.r - b.r) + std::abs(a.c - b.c);
};

std::vector<Pos> a_star(const std::vector<std::vector<int>> &grid, Pos start,
                        Pos goal) {
  int R = (int)grid.size(), C = (int)grid[0].size();
  auto idx = [&](Pos p) { return p.r * C + p.c; };
  const int INF = std::numeric_limits<int>::max();
  std::vector<int> g(R * C, INF), parent(R * C, -1);
  std::vector<bool> closed(R * C, false);
  using PQ = std::pair<int, int>;
  std::priority_queue<PQ, std::vector<PQ>, std::greater<PQ>> pq;
  g[idx(start)] = 0;
  pq.push({manhattan(start, goal), idx(start)});
  int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
  while (!pq.empty()) {
    auto [f, u] = pq.top();
    pq.pop();
    if (u == idx(goal))
      break;
    if (closed[u])
      continue;
    closed[u] = true;
    Pos cur = {u / C, u % C};
    for (int d = 0; d < 4; d++) {
      Pos nb = {cur.r + dx[d], cur.c + dy[d]};
      if (nb.r < 0 || nb.r >= R || nb.c < 0 || nb.c >= C ||
          grid[nb.r][nb.c] == 1 || closed[idx(nb)])
        continue;
      int ng = g[u] + 1;
      if (ng < g[idx(nb)]) {
        g[idx(nb)] = ng;
        parent[idx(nb)] = u;
        pq.push({ng + manhattan(nb, goal), idx(nb)});
      }
    }
  }
  std::vector<Pos> path;
  for (int cur = idx(goal); cur != -1; cur = parent[cur])
    path.push_back({cur / C, cur % C});
  std::reverse(path.begin(), path.end());
  return path;
}

int main() {
  std::vector<std::vector<int>> grid = {{0, 0, 0, 0, 0},
                                        {0, 1, 1, 0, 0},
                                        {0, 0, 0, 1, 0},
                                        {0, 0, 0, 1, 0},
                                        {0, 0, 0, 0, 0}};
  auto path = a_star(grid, {0, 0}, {4, 4});
  for (auto p : path)
    std::cout << "(" << p.r << "," << p.c << ") ";
  std::cout << "\n";
}
