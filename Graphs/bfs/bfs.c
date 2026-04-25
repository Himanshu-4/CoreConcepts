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

void bfs(const graph_t *g, int src) {
  bool visited[MAX_V] = {false};
  int queue[MAX_V];
  int head = 0, tail = 0;
  visited[src] = true;
  queue[tail++] = src;
  printf("BFS from %d: ", src);
  while (head < tail) {
    int u = queue[head++];
    printf("%d ", u);
    for (int i = 0; i < g->deg[u]; i++) {
      int w = g->adj[u][i];
      if (!visited[w]) {
        visited[w] = true;
        queue[tail++] = w;
      }
    }
  }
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
  bfs(&g, 0);
  return 0;
}
