// Dijkstra's shortest path — adjacency matrix, no STL
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_V 8
#define INF INT_MAX

typedef struct {
  int w[MAX_V][MAX_V];
  int v;
} wgraph_t;
void wg_init(wgraph_t *g, int v) {
  g->v = v;
  for (int i = 0; i < v; i++)
    for (int j = 0; j < v; j++)
      g->w[i][j] = (i == j) ? 0 : INF;
}
void wg_edge(wgraph_t *g, int u, int v, int w) {
  g->w[u][v] = w;
  g->w[v][u] = w;
}

void dijkstra(const wgraph_t *g, int src) {
  int dist[MAX_V];
  bool done[MAX_V];
  for (int i = 0; i < g->v; i++) {
    dist[i] = INF;
    done[i] = false;
  }
  dist[src] = 0;
  for (int iter = 0; iter < g->v; iter++) {
    int u = -1;
    for (int i = 0; i < g->v; i++)
      if (!done[i] && (u == -1 || dist[i] < dist[u]))
        u = i;
    if (dist[u] == INF)
      break;
    done[u] = true;
    for (int v = 0; v < g->v; v++)
      if (g->w[u][v] != INF && dist[u] + g->w[u][v] < dist[v])
        dist[v] = dist[u] + g->w[u][v];
  }
  printf("Dijkstra from %d:\n", src);
  for (int i = 0; i < g->v; i++)
    printf("  to %d: %s\n", i,
           dist[i] == INF               ? "INF"
           : (printf(""), dist[i] >= 0) ? ""
                                        : " ");
  for (int i = 0; i < g->v; i++) {
    if (dist[i] == INF)
      printf("  to %d: INF\n", i);
    else
      printf("  to %d: %d\n", i, dist[i]);
  }
}

int main(void) {
  wgraph_t g;
  wg_init(&g, 5);
  wg_edge(&g, 0, 1, 4);
  wg_edge(&g, 0, 2, 1);
  wg_edge(&g, 2, 1, 2);
  wg_edge(&g, 1, 3, 1);
  wg_edge(&g, 2, 3, 5);
  wg_edge(&g, 3, 4, 3);
  dijkstra(&g, 0);
  return 0;
}
