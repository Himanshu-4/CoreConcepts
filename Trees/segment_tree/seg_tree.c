#include <stddef.h>
#include <stdio.h>

#define SEG_MAX 1024

typedef struct {
  int tree[4 * SEG_MAX];
  int n;
} seg_tree_t;

static void build(seg_tree_t *s, const int *a, int node, int l, int r) {
  if (l == r) {
    s->tree[node] = a[l];
    return;
  }
  int m = (l + r) / 2;
  build(s, a, 2 * node, l, m);
  build(s, a, 2 * node + 1, m + 1, r);
  s->tree[node] = s->tree[2 * node] + s->tree[2 * node + 1];
}
static void update(seg_tree_t *s, int node, int l, int r, int idx, int val) {
  if (l == r) {
    s->tree[node] = val;
    return;
  }
  int m = (l + r) / 2;
  if (idx <= m)
    update(s, 2 * node, l, m, idx, val);
  else
    update(s, 2 * node + 1, m + 1, r, idx, val);
  s->tree[node] = s->tree[2 * node] + s->tree[2 * node + 1];
}
static int query(seg_tree_t *s, int node, int l, int r, int ql, int qr) {
  if (qr < l || r < ql)
    return 0;
  if (ql <= l && r <= qr)
    return s->tree[node];
  int m = (l + r) / 2;
  return query(s, 2 * node, l, m, ql, qr) +
         query(s, 2 * node + 1, m + 1, r, ql, qr);
}

void seg_build(seg_tree_t *s, const int *a, int n) {
  s->n = n;
  build(s, a, 1, 0, n - 1);
}
void seg_update(seg_tree_t *s, int idx, int val) {
  update(s, 1, 0, s->n - 1, idx, val);
}
int seg_query(seg_tree_t *s, int ql, int qr) {
  return query(s, 1, 0, s->n - 1, ql, qr);
}

int main(void) {
  int a[] = {1, 3, 5, 7, 9, 11};
  int n = 6;
  seg_tree_t seg;
  seg_build(&seg, a, n);
  printf("sum [1,3] = %d\n", seg_query(&seg, 1, 3)); /* 3+5+7=15 */
  printf("sum [0,5] = %d\n", seg_query(&seg, 0, 5)); /* 36 */
  seg_update(&seg, 1, 10);
  printf("after update idx1=10, sum [1,3] = %d\n",
         seg_query(&seg, 1, 3)); /* 10+5+7=22 */
  return 0;
}
