#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define TRIE_ALPHA 26
typedef struct trie_node {
  struct trie_node *children[TRIE_ALPHA];
  int is_end;
} trie_node_t;

static trie_node_t *make_node(void) { return calloc(1, sizeof(trie_node_t)); }

void trie_insert(trie_node_t *root, const char *word) {
  trie_node_t *cur = root;
  for (; *word; word++) {
    int idx = *word - 'a';
    if (!cur->children[idx])
      cur->children[idx] = make_node();
    cur = cur->children[idx];
  }
  cur->is_end = 1;
}
int trie_search(trie_node_t *root, const char *word) {
  trie_node_t *cur = root;
  for (; *word; word++) {
    int idx = *word - 'a';
    if (!cur->children[idx])
      return 0;
    cur = cur->children[idx];
  }
  return cur->is_end;
}
int trie_starts_with(trie_node_t *root, const char *prefix) {
  trie_node_t *cur = root;
  for (; *prefix; prefix++) {
    int idx = *prefix - 'a';
    if (!cur->children[idx])
      return 0;
    cur = cur->children[idx];
  }
  return 1;
}
void trie_free(trie_node_t *node) {
  if (!node)
    return;
  for (int i = 0; i < TRIE_ALPHA; i++)
    trie_free(node->children[i]);
  free(node);
}

int main(void) {
  trie_node_t *root = make_node();
  const char *words[] = {"apple", "app", "apply", "apt", "bat"};
  for (int i = 0; i < 5; i++)
    trie_insert(root, words[i]);
  printf("search 'app'   : %d\n", trie_search(root, "app"));
  printf("search 'ap'    : %d\n", trie_search(root, "ap"));
  printf("prefix 'ap'    : %d\n", trie_starts_with(root, "ap"));
  printf("prefix 'cat'   : %d\n", trie_starts_with(root, "cat"));
  trie_free(root);
  return 0;
}
