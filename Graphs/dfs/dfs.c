#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_V 8

typedef struct {
  int adj[MAX_V][MAX_V];
  int deg[MAX_V];
  int v;
} graph_t;
void g_init(graph_t *g, int v) {
  g->v = v;
  memset(g->adj, 0, sizeof(g->adj));
  memset(g->deg, 0, sizeof(g->deg));
}
void g_edge(graph_t *g, int u, int w) {
  g->adj[u][g->deg[u]++] = w;
  g->adj[w][g->deg[w]++] = u;
}

static bool visited[MAX_V];
static void dfs_rec(const graph_t *g, int u) {
  visited[u] = true;
  printf("%d ", u);
  for (int i = 0; i < g->deg[u]; i++)
    if (!visited[g->adj[u][i]])
      dfs_rec(g, g->adj[u][i]);
}
void dfs(const graph_t *g, int src) {
  memset(visited, 0, sizeof(visited));
  printf("DFS from %d: ", src);
  dfs_rec(g, src);
  printf("\n");
}

int main(void) {
  graph_t g;
  g_init(&g, 6);
  g_edge(&g, 0, 1);
  g_edge(&g, 0, 2);
  g_edge(&g, 1, 3);
  g_edge(&g, 2, 4);
  g_edge(&g, 3, 5);
  dfs(&g, 0);
  return 0;
}
