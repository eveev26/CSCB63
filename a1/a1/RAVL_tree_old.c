/*
 *  RAVL (augmented with Rank AVL) tree implementation.
 *  Author (starter code): Anya Tafliovich.
 *  Based on materials developed by F. Estrada.
 */

#include "RAVL_tree.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

/*************************************************************************
 ** Suggested helper functions
 *************************************************************************/

/* Returns the height (number of nodes on the longest root-to-leaf path) of
 * the tree rooted at node 'node'. Returns 0 if 'node' is NULL.  Note: this
 * should be an O(1) operation.
 */
int height(RAVL_Node* node){
  if (node == NULL) return 0;
  return node -> height;
}

/* Returns the size (number of nodes) of the tree rooted at node 'node'.
 * Returns 0 if 'node' is NULL.  Note: this should be an O(1) operation.
 */
int size(RAVL_Node* node){
  if (node == NULL) return 0;
  return node -> size;
}

/* Updates the height of the tree rooted at node 'node' based on the heights
 * of its children. Note: this should be an O(1) operation.
 */
void updateHeight(RAVL_Node* node){
  if (node -> left == NULL && node -> right == NULL){
    node -> height = 1;
  } else if (node -> left == NULL) {
    node -> height = 1 + node -> right -> height;
  } else if (node -> right == NULL) {
    node -> height = 1 + node -> left -> height;
  } else {
    node -> height = 1 + MAX(node -> left -> height, node -> right -> height);
  }
}

/* Updates the size of the tree rooted at node 'node' based on the sizes
 * of its children. Note: this should be an O(1) operation.
 */
void updateSize(RAVL_Node* node) {
  if (node -> left == NULL && node -> right == NULL){
    node -> size = 1;
  } else if (node -> left == NULL) {
    node -> size = 1 + node -> right -> size;
  } else if (node -> right == NULL) {
    node -> size = 1 + node -> left -> size;
  } else {
    node -> size = 1 + node -> left -> size + node -> right -> size;
  }
}

/* Returns the balance factor (height of left subtree - height of right
 * subtree) of node 'node'. Returns 0 if node is NULL.  Note: this should be
 * an O(1) operation.
 */
int balanceFactor(RAVL_Node* node) {
  if (node -> left == NULL && node -> right == NULL){
    return 0;
  } else if (node -> left == NULL) {
    return 0 - height(node -> right);
  } else if (node -> right == NULL) {
    return height(node -> left);
  } else {
    return height(node -> left) - height(node -> right);
  }
}

/* Returns the result of performing the corresponding rotation in the RAVL
 * tree rooted at 'node'.
 */
// single rotations: right/clockwise
RAVL_Node* rightRotation(RAVL_Node* node) {
  RAVL_Node* new_root = node -> left;
  node -> left = new_root -> right;
  new_root -> right = node;
  updateHeight(node);
  updateSize(node);
  updateHeight(new_root);
  updateSize(new_root);
  return new_root;

}
// single rotations: left/counter-clockwise
RAVL_Node* leftRotation(RAVL_Node* node) {
  RAVL_Node* new_root = node -> right;
  node -> right = new_root -> left;
  new_root -> left = node;
  updateHeight(node);
  updateSize(node);
  updateHeight(new_root);
  updateSize(new_root);
  return new_root;
}
// double rotation: right/clockwise then left/counter-clockwise
RAVL_Node* rightLeftRotation(RAVL_Node* node) {
  node -> right = rightRotation(node -> right);
  return leftRotation(node);
}
// double rotation: left/counter-clockwise then right/clockwise
RAVL_Node* leftRightRotation(RAVL_Node* node) {
  node -> left = leftRotation(node -> left);
  return rightRotation(node);
}

/* Returns the successor node of 'node'. */
RAVL_Node* successor(RAVL_Node* node) {
  if (node == NULL || node -> right == NULL) return NULL;
  RAVL_Node* curr_node = node -> right;
  while (curr_node -> left != NULL) {
    curr_node = curr_node -> left;
  }
  return curr_node;
}

/* Creates and returns an RAVL tree node with key 'key', value 'value', height
 * and size of 1, and left and right subtrees NULL.
 */
RAVL_Node* createNode(int key, void* value) {
  RAVL_Node* node = (RAVL_Node*) calloc(1, sizeof(RAVL_Node));
  node -> key = key;
  node -> value = value;
  node -> height = 1;
  node -> size = 1;
  node -> left = NULL;
  node -> right = NULL;
  return node;
}

RAVL_Node* rebalance(RAVL_Node* node) {
  if (balanceFactor(node) == 2) {
    if (balanceFactor(node -> left) == 1) {
      return rightRotation(node);
    } else if (balanceFactor(node -> left) == -1){
      return leftRightRotation(node);
    }
  } else if (balanceFactor(node) == -2) {
    if (balanceFactor(node -> right) == -1) {
      return leftRotation(node);
    } else if (balanceFactor(node -> right) == 1) {
      return rightLeftRotation(node);
    }
  } return node;
}

/*************************************************************************
 ** Provided functions
 *************************************************************************/

void printTreeInorder_(RAVL_Node* node, int offset) {
  if (node == NULL) return;
  printTreeInorder_(node->right, offset + 1);
  printf("%*s %d [%d / %d]\n", offset, "", node->key, node->height, node->size);
  printTreeInorder_(node->left, offset + 1);
}

void printTreeInorder(RAVL_Node* node) { printTreeInorder_(node, 0); }

void deleteTree(RAVL_Node* node) {
  if (node == NULL) return;
  deleteTree(node->left);
  deleteTree(node->right);
  free(node);
}

/*************************************************************************
 ** Required functions
 ** Must run in O(log n) where n is the number of nodes in a tree rooted
 **  at 'node'.
 *************************************************************************/

RAVL_Node* search(RAVL_Node* node, int key) { 
  if (node == NULL) return NULL; 
  if (node -> key == key) return node;
  else if (node -> key > key) return search(node -> left, key);
  else return search(node -> right, key);
}

RAVL_Node* insert(RAVL_Node* node, int key, void* value) {
  if (node == NULL) {
    return createNode(key, value);
  }

  if (node -> key > key) {
    node -> left = insert(node -> left, key, value);
  } else if (node -> key < key) {
    node -> right = insert(node -> right, key, value);
  }

  updateSize(node);
  updateHeight(node);
  return rebalance(node);
}

RAVL_Node* delete(RAVL_Node* node, int key) { 
  if (node == NULL) return NULL;

  if (node -> key == key) {
    if (node -> left == NULL && node -> right == NULL) {
      free(node);
      return NULL;
    } else if (node -> left == NULL) {
      RAVL_Node* temp = node;
      free(node);
      return temp -> right;
    } else if (node -> right == NULL) {
      RAVL_Node* temp = node;
      free(node);
      return temp -> left;
    } else {
      RAVL_Node* successor_node = successor(node);
      int successor_key = successor_node -> key;
      void* successor_value = successor_node -> value;
      node -> right = delete(node -> right, successor_key);
      RAVL_Node* new_node = createNode(successor_key, successor_value);
      new_node -> left = node -> left;
      new_node -> right = node -> right;
      free(node);
      updateHeight(new_node);
      updateSize(new_node);
      return new_node;
    }
  } else if (node -> key > key) {
    node -> left = delete(node -> left, key);
  } else if (node -> key < key) {
    node -> right = delete(node -> right, key);
  }

  updateHeight(node);
  updateSize(node);
  return rebalance(node);
}

int rank(RAVL_Node* node, int key) {
  if (node == NULL) return NOTIN;
  if (node -> key == key) {
    return size(node -> left) + 1;
  } else if (node -> key > key) {
    return rank(node -> left, key);
  } else {
    int right_rank = rank(node -> right, key);
    if (right_rank != NOTIN) {
      return size(node -> left) + 1 + right_rank;
    } return NOTIN;
  }
}

RAVL_Node* findRank(RAVL_Node* node, int rank) { 
  if (node == NULL) return NULL;
  int r = size(node -> left) + 1;
  if (rank == r) {
    return node;
  } else if (rank < r) {
    return findRank(node -> left, rank);
  } else {
    return findRank(node -> right, rank - r);
  }
}
