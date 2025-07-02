#include <stdio.h>
#include <stdlib.h>
#include "avl_tree.h"

int main() {
  int avlCounter = 0, rubroCounter = 0, bCounter = 0;

  testAvlTree();
  for (int i = 0; i < 10; i++) {
  }

  printf("Número de operações Árvore AVL: %d\n", avlCounter);
  printf("Número de operações Árvore Rubro: %d\n", rubroCounter);
  printf("Número de operações Árvore B: %d\n", bCounter);

  return 0;
}