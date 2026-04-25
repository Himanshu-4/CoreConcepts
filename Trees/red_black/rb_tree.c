// Source: https://en.wikipedia.org/wiki/Red%E2%80%93black_tree
// Left-leaning Red-Black tree (simplified Sedgewick variant)
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum { RED, BLACK } color_t;

typedef struct rb_node {
  int data;
  color_t color;
  struct rb_node *left, *right;
} rb_node_t;

static bool is_red(rb_node_t *n) { return n && n->color == RED; }

static rb_node_t *make_node(int d) {
  rb_node_t *n = malloc(sizeof(rb_node_t));
  n->data = d;
  n->color = RED;
  n->left = n->right = NULL;
  return n;
}
static rb_node_t *rot_left(rb_node_t *h) {
  rb_node_t *x = h->right;
  h->right = x->left;
  x->left = h;
  x->color = h->color;
  h->color = RED;
  return x;
}
static rb_node_t *rot_right(rb_node_t *h) {
  rb_node_t *x = h->left;
  h->left = x->right;
  x->right = h;
  x->color = h->color;
  h->color = RED;
  return x;
}
static void flip_colors(rb_node_t *h) {
  h->color = (h->color == RED) ? BLACK : RED;
  h->left->color = (h->left->color == RED) ? BLACK : RED;
  h->right->color = (h->right->color == RED) ? BLACK : RED;
}
rb_node_t *rb_insert(rb_node_t *h, int d) {
  if (!h)
    return make_node(d);
  if (d < h->data)
    h->left = rb_insert(h->left, d);
  else if (d > h->data)
    h->right = rb_insert(h->right, d);
  if (is_red(h->right) && !is_red(h->left))
    h = rot_left(h);
  if (is_red(h->left) && is_red(h->left->left))
    h = rot_right(h);
  if (is_red(h->left) && is_red(h->right))
    flip_colors(h);
  return h;
}
bool rb_search(rb_node_t *h, int d) {
  while (h) {
    if (d == h->data)
      return true;
    h = (d < h->data) ? h->left : h->right;
  }
  return false;
}
void rb_inorder(rb_node_t *h) {
  if (!h)
    return;
  rb_inorder(h->left);
  printf("%d(%s) ", h->data, h->color == RED ? "R" : "B");
  rb_inorder(h->right);
}
void rb_free(rb_node_t *h) {
  if (!h)
    return;
  rb_free(h->left);
  rb_free(h->right);
  free(h);
}

int main(void) {
  rb_node_t *root = NULL;
  int vals[] = {5, 3, 7, 1, 4, 6, 8, 2};
  for (int i = 0; i < 8; i++) {
    root = rb_insert(root, vals[i]);
    root->color = BLACK; /* root is always black */
  }
  printf("Inorder: ");
  rb_inorder(root);
  printf("\n");
  printf("Search 4: %s\n", rb_search(root, 4) ? "found" : "not found");
  printf("Search 9: %s\n", rb_search(root, 9) ? "found" : "not found");
  rb_free(root);
  return 0;
}
