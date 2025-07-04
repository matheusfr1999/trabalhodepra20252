/*Header da árvore B, com as funções e structs declaradas*/
#ifndef BTREE_H
#define BTREE_H

extern int contadorComp;
extern int contadorSplit;

typedef struct no {
  int total;
  int *chaves;
  struct no **filhos;
  struct no *pai;
} No;

typedef struct arvoreB {
  No *raiz;
  int ordem;
} ArvoreB;

No *criaNo(ArvoreB *);
ArvoreB *criaArvore(int);
int pesquisaBinaria(No *, int);
No *localizaNo(ArvoreB *, int);
void adicionaChaveNo(No *, No *, int);
int transbordo(ArvoreB *, No *);
No *divideNo(ArvoreB *, No *);
void adicionaChaveRecursivo(ArvoreB *, No *, No *, int);
void adicionaChave(ArvoreB *, int);
void removeChave(ArvoreB *arvore, int chave);
void removeChaveRec(ArvoreB *arvore, No *no, int chave);
int getPredecessor(No *no);
int getSucessor(No *no);
void removeChaveDeNo(No *no, int idx);
void fundeNos(ArvoreB *arvore, No *pai, int idx);
void emprestaDaEsquerda(ArvoreB *arvore, No *pai, int idx);
void emprestaDaDireita(ArvoreB *arvore, No *pai, int idx);
void rebalanceia(ArvoreB *arvore, No *pai, int idx);


#endif