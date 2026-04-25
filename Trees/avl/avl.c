#include <stdio.h>
#include <stdlib.h>

typedef struct avl_node {
  int data, height;
  struct avl_node *left;
  struct avl_node *right;
} avl_node_t;

static int height(avl_node_t *n) { return n ? n->height : 0; }
static int max2(int a, int b) { return a > b ? a : b; }
static int bf(avl_node_t *n) {
  return n ? height(n->left) - height(n->right) : 0;
}
static void update_height(avl_node_t *n) {
  n->height = 1 + max2(height(n->left), height(n->right));
}

static avl_node_t *rot_right(avl_node_t *y) {
  avl_node_t *x = y->left, *t = x->right;
  x->right = y;
  y->left = t;
  update_height(y);
  update_height(x);
  return x;
}
static avl_node_t *rot_left(avl_node_t *x) {
  avl_node_t *y = x->right, *t = y->left;
  y->left = x;
  x->right = t;
  update_height(x);
  update_height(y);
  return y;
}
static avl_node_t *balance(avl_node_t *n) {
  update_height(n);
  int b = bf(n);
  if (b > 1) {
    if (bf(n->left) < 0)
      n->left = rot_left(n->left);
    return rot_right(n);
  }
  if (b < -1) {
    if (bf(n->right) > 0)
      n->right = rot_right(n->right);
    return rot_left(n);
  }
  return n;
}
avl_node_t *avl_insert(avl_node_t *n, int d) {
  if (!n) {
    avl_node_t *node = malloc(sizeof(avl_node_t));
    node->data = d;
    node->height = 1;
    node->left = node->right = NULL;
    return node;
  }
  if (d < n->data)
    n->left = avl_insert(n->left, d);
  else if (d > n->data)
    n->right = avl_insert(n->right, d);
  return balance(n);
}
void avl_inorder(avl_node_t *n) {
  if (!n)
    return;
  avl_inorder(n->left);
  printf("%d(h=%d) ", n->data, n->height);
  avl_inorder(n->right);
}
void avl_free(avl_node_t *n) {
  if (!n)
    return;
  avl_free(n->left);
  avl_free(n->right);
  free(n);
}

int main(void) {
  avl_node_t *root = NULL;
  int vals[] = {10, 20, 30, 40, 50, 25};
  for (int i = 0; i < 6; i++)
    root = avl_insert(root, vals[i]);
  printf("Inorder (with heights): ");
  avl_inorder(root);
  printf("\n");
  printf("Root: %d, BF: %d\n", root->data, bf(root));
  avl_free(root);
  return 0;
}
