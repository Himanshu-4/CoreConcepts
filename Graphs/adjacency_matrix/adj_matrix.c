#include <stdio.h>
#include <string.h>

#define MAX_V 8

typedef struct {
  int mat[MAX_V][MAX_V];
  int v;
  int directed;
} adj_matrix_t;

void am_init(adj_matrix_t *g, int v, int directed) {
  g->v = v;
  g->directed = directed;
  memset(g->mat, 0, sizeof(g->mat));
}
void am_add_edge(adj_matrix_t *g, int u, int v, int w) {
  g->mat[u][v] = w;
  if (!g->directed)
    g->mat[v][u] = w;
}
void am_print(const adj_matrix_t *g) {
  for (int i = 0; i < g->v; i++) {
    for (int j = 0; j < g->v; j++)
      printf("%d ", g->mat[i][j]);
    printf("\n");
  }
}

int main(void) {
  adj_matrix_t g;
  am_init(&g, 5, 0);
  am_add_edge(&g, 0, 1, 1);
  am_add_edge(&g, 0, 2, 1);
  am_add_edge(&g, 1, 3, 1);
  am_add_edge(&g, 2, 4, 1);
  am_print(&g);
  return 0;
}
