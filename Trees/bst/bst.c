#include <stdio.h>
#include <stdlib.h>

typedef struct bst_node {
  int data;
  struct bst_node *left;
  struct bst_node *right;
} bst_node_t;

bst_node_t *bst_insert(bst_node_t *root, int d) {
  if (!root) {
    bst_node_t *n = malloc(sizeof(bst_node_t));
    n->data = d;
    n->left = n->right = NULL;
    return n;
  }
  if (d < root->data)
    root->left = bst_insert(root->left, d);
  else if (d > root->data)
    root->right = bst_insert(root->right, d);
  return root;
}
bst_node_t *bst_search(bst_node_t *root, int d) {
  if (!root || root->data == d)
    return root;
  return (d < root->data) ? bst_search(root->left, d)
                          : bst_search(root->right, d);
}
static bst_node_t *min_node(bst_node_t *n) {
  while (n->left)
    n = n->left;
  return n;
}
bst_node_t *bst_delete(bst_node_t *root, int d) {
  if (!root)
    return NULL;
  if (d < root->data)
    root->left = bst_delete(root->left, d);
  else if (d > root->data)
    root->right = bst_delete(root->right, d);
  else {
    if (!root->left) {
      bst_node_t *r = root->right;
      free(root);
      return r;
    }
    if (!root->right) {
      bst_node_t *l = root->left;
      free(root);
      return l;
    }
    bst_node_t *succ = min_node(root->right);
    root->data = succ->data;
    root->right = bst_delete(root->right, succ->data);
  }
  return root;
}
void bst_inorder(bst_node_t *n) {
  if (!n)
    return;
  bst_inorder(n->left);
  printf("%d ", n->data);
  bst_inorder(n->right);
}
void bst_free(bst_node_t *n) {
  if (!n)
    return;
  bst_free(n->left);
  bst_free(n->right);
  free(n);
}

int main(void) {
  bst_node_t *root = NULL;
  int vals[] = {5, 3, 7, 1, 4, 6, 8};
  for (int i = 0; i < 7; i++)
    root = bst_insert(root, vals[i]);
  printf("Inorder: ");
  bst_inorder(root);
  printf("\n");
  printf("Search 4: %s\n", bst_search(root, 4) ? "found" : "not found");
  root = bst_delete(root, 3);
  printf("After delete 3: ");
  bst_inorder(root);
  printf("\n");
  bst_free(root);
  return 0;
}
