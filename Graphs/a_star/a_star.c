// A* search on a grid — Manhattan distance heuristic
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 5
#define COLS 5
#define MAX_NODES (ROWS * COLS)
#define INF INT_MAX

typedef struct {
  int r, c;
} pos_t;
static int h(pos_t a, pos_t b) { return abs(a.r - b.r) + abs(a.c - b.c); }

static int grid[ROWS][COLS] = {
    {0, 0, 0, 0, 0}, {0, 1, 1, 0, 0}, {0, 0, 0, 1, 0},
    {0, 0, 0, 1, 0}, {0, 0, 0, 0, 0},
};

static int idx(pos_t p) { return p.r * COLS + p.c; }

void a_star(pos_t start, pos_t goal) {
  int g[MAX_NODES], f[MAX_NODES];
  bool closed[MAX_NODES];
  int parent[MAX_NODES];
  for (int i = 0; i < MAX_NODES; i++) {
    g[i] = INF;
    f[i] = INF;
    closed[i] = false;
    parent[i] = -1;
  }
  g[idx(start)] = 0;
  f[idx(start)] = h(start, goal);

  int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
  for (int iter = 0; iter < MAX_NODES * MAX_NODES; iter++) {
    /* find min f in open */
    int u = -1, best = INF;
    for (int i = 0; i < MAX_NODES; i++)
      if (!closed[i] && g[i] != INF && f[i] < best) {
        best = f[i];
        u = i;
      }
    if (u < 0 || u == idx(goal))
      break;
    closed[u] = true;
    pos_t cur = {u / COLS, u % COLS};
    for (int d = 0; d < 4; d++) {
      pos_t nb = {cur.r + dx[d], cur.c + dy[d]};
      if (nb.r < 0 || nb.r >= ROWS || nb.c < 0 || nb.c >= COLS ||
          grid[nb.r][nb.c] == 1 || closed[idx(nb)])
        continue;
      int ng = g[u] + 1;
      if (ng < g[idx(nb)]) {
        g[idx(nb)] = ng;
        f[idx(nb)] = ng + h(nb, goal);
        parent[idx(nb)] = u;
      }
    }
  }
  printf("A* path (reversed): ");
  int cur = idx(goal);
  while (cur != -1) {
    printf("(%d,%d) ", cur / COLS, cur % COLS);
    cur = parent[cur];
  }
  printf("\n");
}

int main(void) {
  a_star((pos_t){0, 0}, (pos_t){4, 4});
  return 0;
}
