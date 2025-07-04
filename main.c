/*Código principal*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "arvoreB.h"
#include "arvore_rb.h"
#include "avl_tree.h"

int main() {
  FILE *output;
  output = fopen("output.txt", "w");
  if (output == NULL) printf("ERRO!!!!!!!!!");
  srand(time(NULL));
  
  ArvoreB *arvoreB1 = criaArvore(1);
  ArvoreB *arvoreB5 = criaArvore(5);
  ArvoreB *arvoreB10 = criaArvore(10);
  ArvoreRB *arvoreRB = criar();
  int qtdElementos;

  printf("Digite a quantidade de elementos para os proximos 10 testes:\n");
  scanf("%d", &qtdElementos);
  
  for (int i = 0; i < qtdElementos; i++) {
    adicionar(arvoreRB, rand() % 10000);
    adicionaChave(arvoreB1, rand() % 10000);
  }
  printf("Numero de operacoes B COM ELEMENTOS: %d\nSplits: %d\n", contadorComp, contadorSplit);   
  printf("Numero de operacoes RB COM ELEMENTOS: %d\nRotacoes: %d\n", contadorCompRB, contadorRotacao);  
  printf("Numero de operacoes AVL COM ELEMENTOS: %d", avlCounter);  
  
  fclose(output);
  return 0;
}

