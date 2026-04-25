// Connected components — BFS/union-find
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
  memset(g->deg, 0, sizeof(g->deg));
}
void g_edge(graph_t *g, int u, int w) {
  g->adj[u][g->deg[u]++] = w;
  g->adj[w][g->deg[w]++] = u;
}

int connected_components(const graph_t *g) {
  bool visited[MAX_V] = {false};
  int count = 0;
  for (int s = 0; s < g->v; s++) {
    if (visited[s])
      continue;
    count++;
    int queue[MAX_V];
    int head = 0, tail = 0;
    visited[s] = true;
    queue[tail++] = s;
    while (head < tail) {
      int u = queue[head++];
      for (int i = 0; i < g->deg[u]; i++) {
        int w = g->adj[u][i];
        if (!visited[w]) {
          visited[w] = true;
          queue[tail++] = w;
        }
      }
    }
  }
  return count;
}

int main(void) {
  graph_t g;
  g_init(&g, 7);
  g_edge(&g, 0, 1);
  g_edge(&g, 1, 2); /* component 1 */
  g_edge(&g, 3, 4); /* component 2 */
  /* 5, 6 isolated — components 3, 4 */
  printf("connected components: %d\n", connected_components(&g));
  return 0;
}
