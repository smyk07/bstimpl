/*
 * Binary Search Tree
 *
 * Operations:
 *
 * [x] SEARCH
 * [x] MIN
 * [x] MAX
 * [x] PREDECESSOR
 * [x] SUCCESSOR
 * [x] INSERT
 * [x] DELETE
 *
 * Walking / Traversal:
 *
 * [x] PRE_ORDER
 * [x] IN_ORDER
 * [x] POST_ORDER
 */

#ifndef BST_H
#define BST_H

#include <stdint.h>

typedef struct BST {
  uint64_t key;

  /*
   * We can use a stack during traversal instead, but for now a parent field is
   * alright.
   */
  struct BST *parent;

  struct BST *ltree;
  struct BST *rtree;
} BST;

void bst_pre_order_walk(BST *root);

void bst_in_order_walk(BST *root);

void bst_post_order_walk(BST *root);

BST *bst_search(BST *root, uint64_t key);

BST *bst_min(BST *root);

BST *bst_max(BST *root);

BST *bst_predecessor(BST *root);

BST *bst_successor(BST *root);

void bst_insert(BST **root_ptr, BST *node);

BST *bst_delete(BST **root_ptr, BST *node);

#endif // !BST_H
