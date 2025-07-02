#include <stdio.h>
#include <stdlib.h>
#ifndef AVL_TREE_H
#define AVL_TREE_H

typedef struct avlNode
{
  struct avlNode *parent;
  struct avlNode *left;
  struct avlNode *right;
  int value;
  int height;
} AvlNode;

typedef struct avlTree
{
  struct avlNode *root;
} AvlTree;

void avlBalance(AvlTree *, AvlNode *);
int height(AvlNode *);
int bf(AvlNode *);
AvlNode *srr(AvlTree *, AvlNode *);
AvlNode *slr(AvlTree *, AvlNode *);
AvlNode *drr(AvlTree *, AvlNode *);
AvlNode *dlr(AvlTree *, AvlNode *);

int avlMax(int firstValue, int secondValue)
{
  return firstValue > secondValue ? firstValue : secondValue;
}

AvlTree *avlCreate()
{
  AvlTree *avlTree = (AvlTree *)malloc(sizeof(AvlTree));
  avlTree->root = NULL;

  return avlTree;
}

int isAvlTreeEmpty(AvlTree *avlTree) { return avlTree->root == NULL; }

void avlAddValue(AvlTree *avlTree, int newValue)
{
  AvlNode *currentNode = avlTree->root;

  while (currentNode != NULL)
  {
    if (newValue > currentNode->value)
    {
      if (currentNode->right != NULL)
      {
        currentNode = currentNode->right;
      }
      else
      {
        break;
      }
    }
    else
    {
      if (currentNode->left != NULL)
      {
        currentNode = currentNode->left;
      }
      else
      {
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

  if (currentNode == NULL)
  {
    avlTree->root = newNode;
  }
  else
  {
    if (newValue > currentNode->value)
    {
      currentNode->right = newNode;
    }
    else
    {
      currentNode->left = newNode;
    }

    avlBalance(avlTree, currentNode);
  }
}

AvlNode *avlLocate(AvlNode *currentNode, int needle)
{
  while (currentNode != NULL)
  {
    if (currentNode->value == needle)
    {
      return currentNode;
    }

    currentNode =
        needle < currentNode->value ? currentNode->left : currentNode->right;
  }

  return NULL;
}

void avlRun(AvlNode *currentNode, void (*callback)(int))
{
  if (currentNode != NULL)
  {
    avlRun(currentNode->left, callback);
    callback(currentNode->value);
    avlRun(currentNode->right, callback);
  }
}

void avlVisit(int valueToVisit) { printf("%d ", valueToVisit); }

void avlBalance(AvlTree *avlTree, AvlNode *avlNode)
{
  while (avlNode != NULL)
  {
    avlNode->height = avlMax(height(avlNode->left), height(avlNode->right)) + 1;
    int factor = bf(avlNode);

    if (factor > 1)
    {
      if (bf(avlNode->left) > 0)
      {
        printf("srr(%d)\n", avlNode->value);
        srr(avlTree, avlNode);
      }
      else
      {
        printf("drr(%d)\n", avlNode->value);
        drr(avlTree, avlNode);
      }
    }
    else if (factor < -1)
    {
      if (bf(avlNode->right) < 0)
      {
        printf("slr(%d)\n", avlNode->value);
        slr(avlTree, avlNode);
      }
      else
      {
        printf("dlr(%d)\n", avlNode->value);
        dlr(avlTree, avlNode);
      }
    }

    avlNode = avlNode->parent;
  }
}

int height(AvlNode *avlNode)
{
  return avlNode != NULL ? avlNode->height : 0;
}

int bf(AvlNode *avlNode)
{
  int left = 0, right = 0;

  if (avlNode->left != NULL)
  {
    left = avlNode->left->height;
  }

  if (avlNode->right != NULL)
  {
    right = avlNode->right->height;
  }

  return left - right;
}

AvlNode *slr(AvlTree *avlTree, AvlNode *avlNode)
{
  AvlNode *parentNode = avlNode->parent;
  AvlNode *rightNode = avlNode->right;

  if (rightNode->left != NULL)
  {
    rightNode->left->parent = avlNode;
  }

  avlNode->right = rightNode->left;
  avlNode->parent = rightNode;

  rightNode->left = avlNode;
  rightNode->parent = parentNode;

  if (parentNode == NULL)
  {
    avlTree->root = rightNode;
  }
  else
  {
    if (parentNode->left == avlNode)
    {
      parentNode->left = rightNode;
    }
    else
    {
      parentNode->right = rightNode;
    }
  }

  avlNode->height = avlMax(height(avlNode->left), height(avlNode->right)) + 1;
  rightNode->height = avlMax(height(rightNode->left), height(rightNode->right)) + 1;

  return rightNode;
}

AvlNode *srr(AvlTree *avlTree, AvlNode *avlNode)
{
  AvlNode *parentNode = avlNode->parent;
  AvlNode *leftNode = avlNode->left;

  if (leftNode->right != NULL)
  {
    leftNode->right->parent = avlNode;
  }

  avlNode->left = leftNode->right;
  avlNode->parent = leftNode;

  leftNode->right = avlNode;
  leftNode->parent = parentNode;

  if (parentNode == NULL)
  {
    avlTree->root = leftNode;
  }
  else
  {
    if (parentNode->left == avlNode)
    {
      parentNode->left = leftNode;
    }
    else
    {
      parentNode->right = leftNode;
    }
  }

  avlNode->height = avlMax(height(avlNode->left), height(avlNode->right)) + 1;
  leftNode->height = avlMax(height(leftNode->left), height(leftNode->right)) + 1;

  return leftNode;
}

AvlNode *dlr(AvlTree *avlTree, AvlNode *avlNode)
{
  avlNode->right = srr(avlTree, avlNode->right);
  return slr(avlTree, avlNode);
}

AvlNode *drr(AvlTree *avlTree, AvlNode *avlNode)
{
  avlNode->left = slr(avlTree, avlNode->right);
  return srr(avlTree, avlNode);
}

int testAvlTree()
{
  AvlTree *avlTree = avlCreate();

  avlAddValue(avlTree, 1);
  avlAddValue(avlTree, 2);
  avlAddValue(avlTree, 3);
  avlAddValue(avlTree, 7);
  avlAddValue(avlTree, 6);
  avlAddValue(avlTree, 5);
  avlAddValue(avlTree, 4);

  printf("In-order: ");
  avlRun(avlTree->root, avlVisit);
  printf("\n");
}

#endif