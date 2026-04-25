#include <stdio.h>
#include <stdlib.h>

typedef struct bt_node {
  int data;
  struct bt_node *left;
  struct bt_node *right;
} bt_node_t;

static bt_node_t *make_node(int d) {
  bt_node_t *n = malloc(sizeof(bt_node_t));
  if (!n)
    return NULL;
  n->data = d;
  n->left = n->right = NULL;
  return n;
}
/* BFS-based level-order insertion (complete binary tree) */
void bt_insert(bt_node_t **root, int d) {
  bt_node_t *n = make_node(d);
  if (!n)
    return;
  if (!*root) {
    *root = n;
    return;
  }
  bt_node_t **queue[256];
  int head = 0, tail = 0;
  queue[tail++] = root;
  while (head < tail) {
    bt_node_t **cur = queue[head++];
    if (!(*cur)->left) {
      (*cur)->left = n;
      return;
    } else
      queue[tail++] = &(*cur)->left;
    if (!(*cur)->right) {
      (*cur)->right = n;
      return;
    } else
      queue[tail++] = &(*cur)->right;
  }
}
void bt_preorder(bt_node_t *n) {
  if (!n)
    return;
  printf("%d ", n->data);
  bt_preorder(n->left);
  bt_preorder(n->right);
}
void bt_inorder(bt_node_t *n) {
  if (!n)
    return;
  bt_inorder(n->left);
  printf("%d ", n->data);
  bt_inorder(n->right);
}
void bt_postorder(bt_node_t *n) {
  if (!n)
    return;
  bt_postorder(n->left);
  bt_postorder(n->right);
  printf("%d ", n->data);
}
void bt_level_order(bt_node_t *root) {
  if (!root)
    return;
  bt_node_t *q[256];
  int h = 0, t = 0;
  q[t++] = root;
  while (h < t) {
    bt_node_t *c = q[h++];
    printf("%d ", c->data);
    if (c->left)
      q[t++] = c->left;
    if (c->right)
      q[t++] = c->right;
  }
}
void bt_free(bt_node_t *n) {
  if (!n)
    return;
  bt_free(n->left);
  bt_free(n->right);
  free(n);
}

int main(void) {
  bt_node_t *root = NULL;
  for (int i = 1; i <= 7; i++)
    bt_insert(&root, i);
  printf("Preorder:     ");
  bt_preorder(root);
  printf("\n");
  printf("Inorder:      ");
  bt_inorder(root);
  printf("\n");
  printf("Postorder:    ");
  bt_postorder(root);
  printf("\n");
  printf("Level-order:  ");
  bt_level_order(root);
  printf("\n");
  bt_free(root);
  return 0;
}
