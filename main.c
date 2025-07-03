/*Código principal*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "arvoreB.h"
//#include "arvoreRB.h"

void printador(contA, contB){
  printf("Numero de operacoes COM ELEMENTOS: %d\nSplits: %d\n", contA, contB);
}

int main() {
  FILE *output;
  output = fopen("output.txt", "w");
  if (output == NULL) printf("ERRO!!!!!!!!!");
  srand(time(NULL));
  
  ArvoreB *arvoreB1 = criaArvore(1);
  ArvoreB *arvoreB5 = criaArvore(5);
  ArvoreB *arvoreB10 = criaArvore(10);
  int qtdElementos;

  printf("Digite a quantidade de elementos para os proximos 10 testes:\n");
  scanf("%d", &qtdElementos);
  
  for (int i = 0; i < qtdElementos; i++) {
    adicionaChave(arvoreB1, rand() % 10000);
  }
  printador(contadorComp, contadorSplit);    
    
  fclose(output);
  return 0;
}

