// Kahn's algorithm — BFS-based topological sort for DAGs
#include <stdio.h>
#include <string.h>

#define MAX_V 8

typedef struct {
  int adj[MAX_V][MAX_V];
  int deg[MAX_V];
  int in_deg[MAX_V];
  int v;
} dag_t;

void dag_init(dag_t *g, int v) {
  g->v = v;
  memset(g->deg, 0, sizeof(g->deg));
  memset(g->in_deg, 0, sizeof(g->in_deg));
}
void dag_edge(dag_t *g, int u, int w) {
  g->adj[u][g->deg[u]++] = w;
  g->in_deg[w]++;
}

void topo_sort(const dag_t *g) {
  int in[MAX_V];
  for (int i = 0; i < g->v; i++)
    in[i] = g->in_deg[i];
  int queue[MAX_V], head = 0, tail = 0;
  for (int i = 0; i < g->v; i++)
    if (in[i] == 0)
      queue[tail++] = i;
  printf("Topological order: ");
  while (head < tail) {
    int u = queue[head++];
    printf("%d ", u);
    for (int i = 0; i < g->deg[u]; i++) {
      int w = g->adj[u][i];
      if (--in[w] == 0)
        queue[tail++] = w;
    }
  }
  printf("\n");
}

int main(void) {
  dag_t g;
  dag_init(&g, 6);
  dag_edge(&g, 5, 2);
  dag_edge(&g, 5, 0);
  dag_edge(&g, 4, 0);
  dag_edge(&g, 4, 1);
  dag_edge(&g, 2, 3);
  dag_edge(&g, 3, 1);
  topo_sort(&g);
  return 0;
}
