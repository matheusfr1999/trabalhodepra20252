/*Código principal*/
#include "avl_tree.h"

#define DATA_GROUPS_SIZE 10000
#define DATA_GROUPS_QUANTITY 10
#define TREE_QUANTITIES 5

#define AVL 0
#define RB 1
#define B_ONE 2
#define B_FIVE 3
#define B_TEN 4

int max_items = 2;
int InsertMatrix[DATA_GROUPS_SIZE][TREE_QUANTITIES];
int RemoveMatrix[DATA_GROUPS_SIZE][TREE_QUANTITIES];
int treesMatrix[DATA_GROUPS_SIZE][TREE_QUANTITIES];

int *arrayGen(int size)
{
  srand(time(0));
  int *array = malloc(sizeof(int) * size);

  for (int i = 0; i < size; i++)
  {
    array[i] = rand();
  }

  return array;
}

void avlTreeDataGen(int *valuesArray, int size)
{
  avlCounter = 0;
  AvlTree *avlTree = avlCreate();
  int i;
  for (i = 0; i < size; i++)
  {
    avlAddValue(avlTree, valuesArray[i]);
    InsertMatrix[i][AVL] += avlCounter;
  }
  avlCounter = 0;
  for (i = 0; i < size; i++)
  {
    deleteNode(avlTree, avlTree->root, valuesArray[i]);
    RemoveMatrix[i][AVL] += avlCounter;
  }
}

void criarCsv(int treesMatrix[DATA_GROUPS_SIZE][TREE_QUANTITIES], int size, char *reportName)
{

  FILE *file;
  file = fopen(reportName, "w");

  if (file == NULL)
  {
    printf("Erro ao criar o arquivo");
  }

  fprintf(file, "AVL,RB,B ONE,B FIVE,B TEN\n");

  for (int row = 0; row < DATA_GROUPS_SIZE; row++)
  {
    fprintf(file, "%d,%d,%d,%d,%d\n", treesMatrix[row][AVL], treesMatrix[row][RB], treesMatrix[row][B_ONE], treesMatrix[row][B_FIVE], treesMatrix[row][B_TEN]);
  }

  fclose(file);

  printf("Arquivo CSV criado com sucesso\n");
}

int main()
{
  int valor;

  int row, col;
  for (row = 0; row < DATA_GROUPS_SIZE; row++)
  {
    for (col = 0; col < TREE_QUANTITIES; col++)
    {
      InsertMatrix[row][col] = 0;
      RemoveMatrix[row][col] = 0;
    }
  }

  for (int i = 0; i < DATA_GROUPS_QUANTITY; i++) {
        int *valores = arrayGen(DATA_GROUPS_SIZE);
        avlTreeDataGen(valores, DATA_GROUPS_SIZE);
    }

    for (int i = 0; i < DATA_GROUPS_SIZE; i++) {
        InsertMatrix[i][AVL] = InsertMatrix[i][AVL] / DATA_GROUPS_QUANTITY;

        RemoveMatrix[i][AVL] = RemoveMatrix[i][AVL] / DATA_GROUPS_QUANTITY;
    }

    criarCsv(InsertMatrix, DATA_GROUPS_SIZE, "Relatório Adições.csv");
    criarCsv(RemoveMatrix, DATA_GROUPS_SIZE, "Relatório Remoções.csv");
=======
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

