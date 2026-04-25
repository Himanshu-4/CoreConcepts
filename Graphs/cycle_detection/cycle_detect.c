// Cycle detection — DFS coloring for directed, union-find for undirected
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_V 8

/* --- Directed graph: DFS with 3-color marking --- */
typedef struct {
  int adj[MAX_V][MAX_V];
  int deg[MAX_V];
  int v;
} dgraph_t;
void dg_init(dgraph_t *g, int v) {
  g->v = v;
  memset(g->deg, 0, sizeof(g->deg));
}
void dg_edge(dgraph_t *g, int u, int w) { g->adj[u][g->deg[u]++] = w; }

typedef enum { WHITE = 0, GRAY = 1, BLACK = 2 } color_t;
static color_t color[MAX_V];
static bool has_cycle_dir;

static void dfs_cycle(const dgraph_t *g, int u) {
  color[u] = GRAY;
  for (int i = 0; i < g->deg[u]; i++) {
    int w = g->adj[u][i];
    if (color[w] == GRAY) {
      has_cycle_dir = true;
      return;
    }
    if (color[w] == WHITE)
      dfs_cycle(g, w);
  }
  color[u] = BLACK;
}
bool directed_has_cycle(const dgraph_t *g) {
  memset(color, WHITE, sizeof(color));
  has_cycle_dir = false;
  for (int i = 0; i < g->v; i++)
    if (color[i] == WHITE)
      dfs_cycle(g, i);
  return has_cycle_dir;
}

/* --- Undirected graph: union-find --- */
static int parent[MAX_V];
static int find(int x) {
  return parent[x] == x ? x : parent[x] = find(parent[x]);
}
static bool unite(int a, int b) {
  a = find(a);
  b = find(b);
  if (a == b)
    return false;
  parent[a] = b;
  return true;
}

typedef struct {
  int u, v;
} ue_t;
bool undirected_has_cycle(int n, const ue_t *edges, int e) {
  for (int i = 0; i < n; i++)
    parent[i] = i;
  for (int i = 0; i < e; i++)
    if (!unite(edges[i].u, edges[i].v))
      return true;
  return false;
}

int main(void) {
  dgraph_t dg;
  dg_init(&dg, 4);
  dg_edge(&dg, 0, 1);
  dg_edge(&dg, 1, 2);
  dg_edge(&dg, 2, 0); /* cycle */
  printf("directed cycle: %d\n", directed_has_cycle(&dg));

  ue_t edges[] = {{0, 1}, {1, 2}, {2, 3}, {3, 1}}; /* undirected cycle */
  printf("undirected cycle: %d\n", undirected_has_cycle(4, edges, 4));
  return 0;
}
