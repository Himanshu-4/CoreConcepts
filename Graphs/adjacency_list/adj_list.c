// Adjacency list graph — static arrays, no malloc
#include <stdio.h>
#include <string.h>

#define MAX_V 8
#define MAX_ADJ 8

typedef struct {
  int adj[MAX_V][MAX_ADJ];
  int deg[MAX_V];
  int v_count;
  int directed;
} adj_list_t;

void al_init(adj_list_t *g, int v, int directed) {
  g->v_count = v;
  g->directed = directed;
  memset(g->deg, 0, sizeof(g->deg));
}
void al_add_edge(adj_list_t *g, int u, int v) {
  if (g->deg[u] < MAX_ADJ)
    g->adj[u][g->deg[u]++] = v;
  if (!g->directed && g->deg[v] < MAX_ADJ)
    g->adj[v][g->deg[v]++] = u;
}
void al_print(const adj_list_t *g) {
  for (int u = 0; u < g->v_count; u++) {
    printf("%d: ", u);
    for (int i = 0; i < g->deg[u]; i++)
      printf("%d ", g->adj[u][i]);
    printf("\n");
  }
}

int main(void) {
  adj_list_t g;
  al_init(&g, 6, 0);
  al_add_edge(&g, 0, 1);
  al_add_edge(&g, 0, 2);
  al_add_edge(&g, 1, 3);
  al_add_edge(&g, 2, 4);
  al_add_edge(&g, 3, 5);
  al_add_edge(&g, 4, 5);
  al_print(&g);
  return 0;
}
