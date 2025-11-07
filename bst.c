#include "bst.h"

#include <stdio.h>

void bst_pre_order_walk(BST *root) {
  if (root == NULL)
    return;
  printf("%lu ", root->key);
  bst_pre_order_walk(root->ltree);
  bst_pre_order_walk(root->rtree);
}

void bst_in_order_walk(BST *root) {
  if (root == NULL)
    return;
  bst_in_order_walk(root->ltree);
  printf("%lu ", root->key);
  bst_in_order_walk(root->rtree);
}

void bst_post_order_walk(BST *root) {
  if (root == NULL)
    return;
  bst_post_order_walk(root->ltree);
  bst_post_order_walk(root->rtree);
  printf("%lu ", root->key);
}

BST *bst_search(BST *root, uint64_t key) {
  while (root != NULL && key != root->key) {
    if (key < root->key)
      root = root->ltree;
    else
      root = root->rtree;
  }
  return root;
}

BST *bst_min(BST *root) {
  if (root == NULL)
    return NULL;

  while (root->ltree != NULL) {
    root = root->ltree;
  }
  return root;
}

BST *bst_max(BST *root) {
  if (root == NULL)
    return NULL;

  while (root->rtree != NULL) {
    root = root->rtree;
  }
  return root;
}

BST *bst_predecessor(BST *root) {
  if (root == NULL)
    return NULL;

  if (root->ltree != NULL)
    return bst_min(root->ltree);

  BST *temp = root->parent;
  while (temp != NULL && root == temp->ltree) {
    root = temp;
    temp = temp->parent;
  }
  return temp;
}

BST *bst_successor(BST *root) {
  if (root == NULL)
    return NULL;

  if (root->rtree != NULL)
    return bst_min(root->rtree);

  BST *temp = root->parent;
  while (temp != NULL && root == temp->rtree) {
    root = temp;
    temp = temp->parent;
  }
  return temp;
}

void bst_insert(BST **root_ptr, BST *node) {
  node->ltree = NULL;
  node->rtree = NULL;

  if (*root_ptr == NULL) {
    node->parent = NULL;
    *root_ptr = node;
    return;
  }

  BST *current = *root_ptr;
  BST *temp = NULL;

  while (current != NULL) {
    temp = current;
    if (node->key < current->key)
      current = current->ltree;
    else
      current = current->rtree;
  }

  node->parent = temp;
  if (node->key < temp->key)
    temp->ltree = node;
  else
    temp->rtree = node;
}

static void bst_transplant(BST **root_ptr, BST *u, BST *v) {
  if (u->parent == NULL) {
    *root_ptr = v;
  } else if (u == u->parent->ltree) {
    u->parent->ltree = v;
  } else {
    u->parent->rtree = v;
  }

  if (v != NULL)
    v->parent = u->parent;
}

BST *bst_delete(BST **root_ptr, BST *node) {
  if (node == NULL || root_ptr == NULL || *root_ptr == NULL)
    return NULL;

  if (node->ltree == NULL) {
    bst_transplant(root_ptr, node, node->rtree);
  } else if (node->rtree == NULL) {
    bst_transplant(root_ptr, node, node->ltree);
  } else {
    BST *successor = bst_successor(node);

    if (successor->parent != node) {
      bst_transplant(root_ptr, successor, successor->rtree);
      successor->rtree = node->rtree;
      successor->rtree->parent = successor;
    }

    bst_transplant(root_ptr, node, successor);
    successor->ltree = node->ltree;
    successor->ltree->parent = successor;
  }

  return node;
}
