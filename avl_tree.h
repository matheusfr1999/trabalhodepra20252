#include <stdio.h>
#include <stdlib.h>
#ifndef AVL_TREE_H
#define AVL_TREE_H

unsigned long avlCounter = 0;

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
  avlCounter++;
  return firstValue > secondValue ? firstValue : secondValue;
}

AvlTree *avlCreate()
{
  AvlTree *avlTree = (AvlTree *)malloc(sizeof(AvlTree));
  avlTree->root = NULL;

  return avlTree;
}

int isAvlTreeEmpty(AvlTree *avlTree)
{
  avlCounter++;
  return avlTree->root == NULL;
}

void avlAddValue(AvlTree *avlTree, int newValue)
{
  AvlNode *currentNode = avlTree->root;
  avlCounter++;
  while (currentNode != NULL)
  {
    avlCounter++;
    if (newValue > currentNode->value)
    {
      avlCounter++;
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
      avlCounter++;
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

  avlCounter++;
  if (currentNode == NULL)
  {
    avlTree->root = newNode;
  }
  else
  {
    avlCounter++;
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
  avlCounter++;
  while (currentNode != NULL)
  {
    avlCounter++;
    if (currentNode->value == needle)
    {
      return currentNode;
    }

    avlCounter++;
    currentNode =
        needle < currentNode->value ? currentNode->left : currentNode->right;
  }

  return NULL;
}

void avlRun(AvlNode *currentNode, void (*callback)(int))
{
  avlCounter++;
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
  avlCounter++;
  while (avlNode != NULL)
  {
    avlNode->height = avlMax(height(avlNode->left), height(avlNode->right)) + 1;
    int factor = bf(avlNode);

    avlCounter++;
    if (factor > 1)
    {
      avlCounter++;
      if (bf(avlNode->left) > 0)
      {
        // printf("srr(%d)\n", avlNode->value);
        srr(avlTree, avlNode);
      }
      else
      {
        // printf("drr(%d)\n", avlNode->value);
        drr(avlTree, avlNode);
      }
    }
    else
    {
      avlCounter++;
      if (factor < -1)
      {
        avlCounter++;
        if (bf(avlNode->right) < 0)
        {
          // printf("slr(%d)\n", avlNode->value);
          slr(avlTree, avlNode);
        }
        else
        {
          // printf("dlr(%d)\n", avlNode->value);
          dlr(avlTree, avlNode);
        }
      }
    }

    avlNode = avlNode->parent;
  }
}

int height(AvlNode *avlNode)
{
  avlCounter++;
  return avlNode != NULL ? avlNode->height : 0;
}

int bf(AvlNode *avlNode)
{
  int left = 0, right = 0;

  avlCounter++;
  if (avlNode->left != NULL)
  {
    left = avlNode->left->height;
  }

  avlCounter++;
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

  avlCounter++;
  if (rightNode->left != NULL)
  {
    rightNode->left->parent = avlNode;
  }

  avlNode->right = rightNode->left;
  avlNode->parent = rightNode;

  rightNode->left = avlNode;
  rightNode->parent = parentNode;

  avlCounter++;
  if (parentNode == NULL)
  {
    avlTree->root = rightNode;
  }
  else
  {
    avlCounter++;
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

  avlCounter++;
  if (leftNode->right != NULL)
  {
    leftNode->right->parent = avlNode;
  }

  avlNode->left = leftNode->right;
  avlNode->parent = leftNode;

  leftNode->right = avlNode;
  leftNode->parent = parentNode;

  avlCounter++;
  if (parentNode == NULL)
  {
    avlTree->root = leftNode;
  }
  else
  {
    avlCounter++;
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
  avlNode->left = slr(avlTree, avlNode->left);
  return srr(avlTree, avlNode);
}

AvlNode *minValueNode(AvlNode *avlNode)
{
  AvlNode *currentNode = avlNode;

  avlCounter++;
  while (currentNode->left != NULL)
    currentNode = currentNode->left;

  return currentNode;
}

AvlNode *deleteNode(AvlTree *avlTree, AvlNode *rootNode, int value)
{
  avlCounter++;
  if (rootNode == NULL)
  {
    return rootNode;
  }

  avlCounter++;
  if (value < rootNode->value)
  {
    rootNode->left = deleteNode(avlTree, rootNode->left, value);
  }
  else
  {
    avlCounter++;

    if (value > rootNode->value)
    {
      rootNode->right = deleteNode(avlTree, rootNode->right, value);
    }
    else
    {
      avlCounter++;

      if ((rootNode->left == NULL) || (rootNode->right == NULL))
      {
        AvlNode *temporaryNode = rootNode->left ? rootNode->left : rootNode->right;

        avlCounter++;
        if (temporaryNode == NULL)
        {
          temporaryNode = rootNode;
          rootNode = NULL;
        }
        else
        {
          *rootNode = *temporaryNode;
          free(temporaryNode);
        }
      }
      else
      {
        AvlNode *temporaryNode = minValueNode(rootNode->right);
        rootNode->value = temporaryNode->value;
        rootNode->right = deleteNode(avlTree, rootNode->right, temporaryNode->value);
      }
    }
  }

  avlCounter++;
  if (rootNode == NULL)
    return rootNode;

  rootNode->height = avlMax(height(rootNode->left), height(rootNode->right)) + 1;

  int balance = bf(rootNode);

  avlCounter += 2;
  if (balance > 1 && bf(rootNode->left) >= 0)
    return srr(avlTree, rootNode);

  avlCounter += 2;
  if (balance > 1 && bf(rootNode->left) < 0)
  {
    return drr(avlTree, rootNode);
  }

  avlCounter += 2;
  if (balance < -1 && bf(rootNode->right) <= 0)
    return slr(avlTree, rootNode);

  avlCounter += 2;
  if (balance < -1 && bf(rootNode->right) > 0)
  {
    return dlr(avlTree, rootNode);
  }

  return rootNode;
}

int testAvlTree()
{
  AvlTree *avlTree = avlCreate();

  avlAddValue(avlTree, 30);
  avlAddValue(avlTree, 20);
  avlAddValue(avlTree, 40);
  avlAddValue(avlTree, 10);
  avlAddValue(avlTree, 25);
  avlAddValue(avlTree, 22);
  avlAddValue(avlTree, 50);
  avlAddValue(avlTree, 5);
  avlAddValue(avlTree, 27);
  avlAddValue(avlTree, 24);

  printf("\n esforço arvore AVL inserção: %d", avlCounter);

  avlCounter = 0;

  deleteNode(avlTree, avlTree->root, 5);
  deleteNode(avlTree, avlTree->root, 10);
  deleteNode(avlTree, avlTree->root, 22);
  deleteNode(avlTree, avlTree->root, 24);
  deleteNode(avlTree, avlTree->root, 25);
  deleteNode(avlTree, avlTree->root, 27);

  printf("\n esforço arvore AVL remoção: %d", avlCounter);
}

#endif