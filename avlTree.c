#include <stdio.h>
#include <stdlib.h>
#ifndef AVL_TREE_H
#define AVL_TREE_H

typedef struct avlNode {
  struct avlNode *parent;
  struct avlNode *left;
  struct avlNode *right;
  int value;
  int height;
} AvlNode;

typedef struct avlTree {
  struct avlNode *root;
} AvlTree;

void avlBalance(AvlTree *, AvlNode *);
int height(AvlNode *);
int bf(AvlNode *);
AvlNode *srr(AvlTree *, AvlNode *);
AvlNode *slr(AvlTree *, AvlNode *);
AvlNode *drr(AvlTree *, AvlNode *);
AvlNode *dlr(AvlTree *, AvlNode *);

int avlMax(int firstValue, int secondValue) {
  return firstValue > secondValue ? firstValue : secondValue;
}

AvlTree *avlCreate() {
  AvlTree *avlTree = (AvlTree *)malloc(sizeof(AvlTree));
  avlTree->root = NULL;

  return avlTree;
}

int isAvlTreeEmpty(AvlTree *avlTree) { return avlTree->root == NULL; }

void avlAddValue(AvlTree *avlTree, int newValue) {
  AvlNode *currentNode = avlTree->root;

  while (currentNode != NULL) {
    if (newValue > currentNode->value) {
      if (currentNode->right != NULL) {
        currentNode = currentNode->right;
      } else {
        break;
      }
    } else {
      if (currentNode->left != NULL) {
        currentNode = currentNode->left;
      } else {
        break;
      }
    }
  }

  AvlNode *newNode = malloc(sizeof(AvlNode));
  newNode->value = newValue;
  newNode->parent = currentNode;
  newNode->left = NULL;
  newNode->right = NULL;
  newNode->height = 1;

  if (currentNode == NULL) {
    avlTree->root = newNode;
  } else {
    if (newValue > currentNode->value) {
      currentNode->right = newNode;
    } else {
      currentNode->left = newNode;
    }

    avlBalance(avlTree, currentNode);
  }
}

AvlNode *avlLocate(AvlNode *currentNode, int needle) {
  while (currentNode != NULL) {
    if (currentNode->value == needle) {
      return currentNode;
    }

    currentNode =
        needle < currentNode->value ? currentNode->left : currentNode->right;
  }

  return NULL;
}

void avlRun(AvlNode *currentNode, void (*callback)(int)) {
  if (currentNode != NULL) {
    avlRun(currentNode->left, callback);
    callback(currentNode->value);
    avlRun(currentNode->right, callback);
  }
}

void avlVisit(int valueToVisit) { printf("%d ", valueToVisit); }

#endif