/*
 * Example program demonstratign all operations.
 */

#include "bst.h"
#include <stdio.h>
#include <stdlib.h>

BST *create_new_node(uint64_t key) {
  BST *node = (BST *)malloc(sizeof(BST));
  if (node == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    exit(1);
  }
  node->key = key;
  node->parent = NULL;
  node->ltree = NULL;
  node->rtree = NULL;
  return node;
}

static void destroy_node(BST **root_ptr) {
  if (root_ptr == NULL || *root_ptr == NULL)
    return;

  BST *root = *root_ptr;
  if (root->ltree != NULL)
    destroy_node(&root->ltree);
  if (root->rtree != NULL)
    destroy_node(&root->rtree);
  free(root);
  *root_ptr = NULL;
}

int main(void) {
  BST *tree = NULL;

  printf("1. INSERT operations:\n");
  uint64_t values[] = {50, 30, 70, 20, 40, 60, 80};
  for (int i = 0; i < 7; i++) {
    BST *node = create_new_node(values[i]);
    bst_insert(&tree, node);
    printf("   Inserted: %lu\n", values[i]);
  }
  printf("\n");

  printf("2. TRAVERSAL operations:\n");
  printf("   Pre-order:  ");
  bst_pre_order_walk(tree);
  printf("\n");

  printf("   In-order:   ");
  bst_in_order_walk(tree);
  printf("\n");

  printf("   Post-order: ");
  bst_post_order_walk(tree);
  printf("\n\n");

  printf("3. SEARCH operation:\n");
  BST *found = bst_search(tree, 40);
  if (found != NULL) {
    printf("   Found key 40: %lu\n", found->key);
  }

  found = bst_search(tree, 99);
  if (found == NULL) {
    printf("   Key 99 not found (expected)\n");
  }
  printf("\n");

  printf("4. MIN and MAX operations:\n");
  BST *min_node = bst_min(tree);
  printf("   Minimum: %lu\n", min_node->key);

  BST *max_node = bst_max(tree);
  printf("   Maximum: %lu\n", max_node->key);
  printf("\n");

  printf("5. SUCCESSOR operation:\n");
  BST *node_50 = bst_search(tree, 50);
  BST *succ = bst_successor(node_50);
  printf("   Successor of 50: %lu\n", succ->key);

  BST *node_40 = bst_search(tree, 40);
  succ = bst_successor(node_40);
  printf("   Successor of 40: %lu\n", succ->key);

  BST *node_80 = bst_search(tree, 80);
  succ = bst_successor(node_80);
  if (succ == NULL) {
    printf("   Successor of 80: NULL (80 is maximum)\n");
  }
  printf("\n");

  printf("6. PREDECESSOR operation:\n");
  BST *node_70 = bst_search(tree, 70);
  BST *pred = bst_predecessor(node_70);
  printf("   Predecessor of 70: %lu\n", pred->key);

  BST *node_30 = bst_search(tree, 30);
  pred = bst_predecessor(node_30);
  printf("   Predecessor of 30: %lu\n", pred->key);

  BST *node_20 = bst_search(tree, 20);
  pred = bst_predecessor(node_20);
  if (pred == NULL) {
    printf("   Predecessor of 20: NULL (20 is minimum)\n");
  }
  printf("\n");

  printf("7. DELETE operation:\n");
  printf("   Before deletion (in-order): ");
  bst_in_order_walk(tree);
  printf("\n");

  BST *to_delete = bst_search(tree, 20);
  BST *deleted = bst_delete(&tree, to_delete);
  printf("   Deleted 20 (leaf node)\n");
  free(deleted);

  to_delete = bst_search(tree, 30);
  deleted = bst_delete(&tree, to_delete);
  printf("   Deleted 30 (one child)\n");
  free(deleted);

  to_delete = bst_search(tree, 50);
  deleted = bst_delete(&tree, to_delete);
  printf("   Deleted 50 (two children, root)\n");
  free(deleted);

  printf("   After deletion (in-order):  ");
  bst_in_order_walk(tree);
  printf("\n\n");

  printf("8. Final tree state:\n");
  printf("   Minimum: %lu\n", bst_min(tree)->key);
  printf("   Maximum: %lu\n", bst_max(tree)->key);
  printf("   In-order: ");
  bst_in_order_walk(tree);
  printf("\n");

  destroy_node(&tree);

  return 0;
}
