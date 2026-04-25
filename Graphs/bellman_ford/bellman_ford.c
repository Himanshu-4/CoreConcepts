// Bellman-Ford — detects negative weight cycles
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_V 6
#define MAX_E 16
#define INF INT_MAX / 2

typedef struct {
  int u, v, w;
} edge_t;

void bellman_ford(int n, const edge_t *edges, int e_count, int src) {
  int dist[MAX_V];
  for (int i = 0; i < n; i++)
    dist[i] = INF;
  dist[src] = 0;
  for (int iter = 0; iter < n - 1; iter++)
    for (int i = 0; i < e_count; i++)
      if (dist[edges[i].u] != INF &&
          dist[edges[i].u] + edges[i].w < dist[edges[i].v])
        dist[edges[i].v] = dist[edges[i].u] + edges[i].w;
  /* Check for negative cycles */
  bool neg_cycle = false;
  for (int i = 0; i < e_count; i++)
    if (dist[edges[i].u] != INF &&
        dist[edges[i].u] + edges[i].w < dist[edges[i].v])
      neg_cycle = true;
  printf("Bellman-Ford from %d:\n", src);
  for (int i = 0; i < n; i++)
    printf("  to %d: %d\n", i, dist[i]);
  if (neg_cycle)
    printf("  ** negative cycle detected **\n");
}

int main(void) {
  edge_t edges[] = {{0, 1, 4},  {0, 2, 5}, {1, 3, 3},
                    {2, 1, -2}, {2, 3, 2}, {3, 4, 1}};
  bellman_ford(5, edges, 6, 0);
  return 0;
}
