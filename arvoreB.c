/*Source da árvore B, com a estrutura composta*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "arvoreB.h"

int contadorComp = 0;
int contadorSplit = 0;

No *criaNo(ArvoreB *arvore) {
  int max = arvore->ordem * 2;
  No *no = malloc(sizeof(No));
  no->pai = NULL;
  no->chaves = malloc(sizeof(int) * (max + 1));
  no->filhos = malloc(sizeof(No *) * (max + 2));
  no->total = 0;
  for (int i = 0; i < max + 2; i++)
    no->filhos[i] = NULL;
  return no;
}

ArvoreB *criaArvore(int ordem) {
  ArvoreB *a = malloc(sizeof(ArvoreB));
  a->ordem = ordem;
  a->raiz = criaNo(a);
  return a;
}

int pesquisaBinaria(No *no, int chave) {
  int inicio = 0, fim = no->total - 1, meio;
  while (inicio <= fim) {
    contadorComp++;
    meio = (inicio + fim) / 2;
    if (no->chaves[meio] == chave) return meio;
    else if (no->chaves[meio] > chave) fim = meio - 1;
    else inicio = meio + 1;
  }
  return inicio;
}

No *localizaNo(ArvoreB *arvore, int chave) {
  No *no = arvore->raiz;
  while (no != NULL) {
    contadorComp++;
    int i = pesquisaBinaria(no, chave);
    if (no->filhos[i] == NULL) return no;
    else no = no->filhos[i];
  }
  return NULL;
}

void adicionaChaveNo(No *no, No *novo, int chave) {
  int i = pesquisaBinaria(no, chave);
  contadorComp++;
  for (int j = no->total - 1; j >= i; j--) {
    no->chaves[j + 1] = no->chaves[j];
    no->filhos[j + 2] = no->filhos[j + 1];
  }
  no->chaves[i] = chave;
  no->filhos[i + 1] = novo;
  no->total++;
}

int transbordo(ArvoreB *arvore, No *no) {
  contadorSplit++;
  return no->total > arvore->ordem * 2;
}

No *divideNo(ArvoreB *arvore, No *no) {
  int meio = no->total / 2;
  No *novo = criaNo(arvore);
  novo->pai = no->pai;
  contadorSplit++;
  for (int i = meio + 1; i < no->total; i++) {
    novo->filhos[novo->total] = no->filhos[i];
    novo->chaves[novo->total] = no->chaves[i];
    if (novo->filhos[novo->total]) novo->filhos[novo->total]->pai = novo;
    novo->total++;
  }
  novo->filhos[novo->total] = no->filhos[no->total];
  if (novo->filhos[novo->total]) novo->filhos[novo->total]->pai = novo;
  no->total = meio;
  return novo;
}

void adicionaChaveRecursivo(ArvoreB *arvore, No *no, No *novo, int chave) {
  adicionaChaveNo(no, novo, chave);
  if (transbordo(arvore, no)) {
    contadorComp++;
    int promovido = no->chaves[arvore->ordem];
    No *novoNo = divideNo(arvore, no);
    if (!no->pai) {
      contadorComp++;
      No *pai = criaNo(arvore);
      pai->filhos[0] = no;
      adicionaChaveNo(pai, novoNo, promovido);
      no->pai = pai;
      novoNo->pai = pai;
      arvore->raiz = pai;
    } else {
      adicionaChaveRecursivo(arvore, no->pai, novoNo, promovido);
    }
  }
}

void adicionaChave(ArvoreB *arvore, int chave) {
  No *no = localizaNo(arvore, chave);
  adicionaChaveRecursivo(arvore, no, NULL, chave);
}

int getPredecessor(No *no) {
  No *curr = no->filhos[no->total];
  while (curr->filhos[curr->total] != NULL) {
    contadorComp++; // Comparação dentro do loop
    curr = curr->filhos[curr->total];
  }
  contadorComp++; // Última comparação que falhou
  return curr->chaves[curr->total - 1];
}

int getSucessor(No *no) {
  No *curr = no->filhos[0];
  while (curr->filhos[0] != NULL) {
    contadorComp++;
    curr = curr->filhos[0];
  }
  contadorComp++;
  return curr->chaves[0];
}

void removeChaveDeNo(No *no, int idx) {
  for (int i = idx; i < no->total - 1; i++) {
    contadorComp++;
    no->chaves[i] = no->chaves[i + 1];
  }
  for (int i = idx + 1; i < no->total + 1; i++) {
    contadorComp++;
    no->filhos[i] = no->filhos[i + 1];
  }
  no->total--;
}

void fundeNos(ArvoreB *arvore, No *pai, int idx) {
  comparadorSplit++; // Fusão de nós conta como split
  No *esq = pai->filhos[idx];
  No *dir = pai->filhos[idx + 1];
  int t = arvore->ordem;
  esq->chaves[t] = pai->chaves[idx];
  for (int i = 0; i < dir->total; i++) {
    contadorComp++;
    esq->chaves[i + t + 1] = dir->chaves[i];
  }
  for (int i = 0; i <= dir->total; i++) {
    contadorComp++;
    esq->filhos[i + t + 1] = dir->filhos[i];
    if (dir->filhos[i]) {
      contadorComp++;
      dir->filhos[i]->pai = esq;
    }
  }
  esq->total += dir->total + 1;
  removeChaveDeNo(pai, idx);
  free(dir->chaves);
  free(dir->filhos);
  free(dir);
}

void emprestaDaEsquerda(ArvoreB *arvore, No *pai, int idx) {
  comparadorSplit++;
  No *filho = pai->filhos[idx];
  No *irmEsq = pai->filhos[idx - 1];
  for (int i = filho->total; i > 0; i--) {
    contadorComp++;
    filho->chaves[i] = filho->chaves[i - 1];
    filho->filhos[i + 1] = filho->filhos[i];
  }
  filho->filhos[1] = filho->filhos[0];
  filho->chaves[0] = pai->chaves[idx - 1];
  filho->filhos[0] = irmEsq->filhos[irmEsq->total];
  if (filho->filhos[0]) {
    contadorComp++;
    filho->filhos[0]->pai = filho;
  }
  pai->chaves[idx - 1] = irmEsq->chaves[irmEsq->total - 1];
  irmEsq->total--;
  filho->total++;
}

void emprestaDaDireita(ArvoreB *arvore, No *pai, int idx) {
  comparadorSplit++;
  No *filho = pai->filhos[idx];
  No *irmDir = pai->filhos[idx + 1];
  filho->chaves[filho->total] = pai->chaves[idx];
  filho->filhos[filho->total + 1] = irmDir->filhos[0];
  if (filho->filhos[filho->total + 1]) {
    contadorComp++;
    filho->filhos[filho->total + 1]->pai = filho;
  }
  pai->chaves[idx] = irmDir->chaves[0];
  for (int i = 0; i < irmDir->total - 1; i++) {
    contadorComp++;
    irmDir->chaves[i] = irmDir->chaves[i + 1];
    irmDir->filhos[i] = irmDir->filhos[i + 1];
  }
  irmDir->filhos[irmDir->total - 1] = irmDir->filhos[irmDir->total];
  irmDir->total--;
  filho->total++;
}

void rebalanceia(ArvoreB *arvore, No *pai, int idx) {
  No *filho = pai->filhos[idx];
  int t = arvore->ordem;
  if (idx > 0 && pai->filhos[idx - 1]->total >= t) {
    contadorComp += 2;
    emprestaDaEsquerda(arvore, pai, idx);
  } else if (idx < pai->total && pai->filhos[idx + 1]->total >= t) {
    contadorComp += 2;
    emprestaDaDireita(arvore, pai, idx);
  } else {
    contadorComp += 2;
    if (idx < pai->total)
      fundeNos(arvore, pai, idx);
    else
      fundeNos(arvore, pai, idx - 1);
  }
}

void removeChaveRec(ArvoreB *arvore, No *no, int chave) {
  int idx = pesquisaBinaria(no, chave);
  contadorComp++; // Comparação para encontrar a chave
  if (idx < no->total && no->chaves[idx] == chave) {
    contadorComp++;
    if (!no->filhos[0]) {
      contadorComp++;
      removeChaveDeNo(no, idx);
    } else {
      contadorComp++;
      No *pred = no->filhos[idx];
      if (pred->total >= arvore->ordem) {
        contadorComp++;
        int predecessor = getPredecessor(no);
        no->chaves[idx] = predecessor;
        removeChaveRec(arvore, pred, predecessor);
      } else {
        contadorComp++;
        No *succ = no->filhos[idx + 1];
        if (succ->total >= arvore->ordem) {
          contadorComp++;
          int successor = getSucessor(no);
          no->chaves[idx] = successor;
          removeChaveRec(arvore, succ, successor);
        } else {
          contadorComp++;
          fundeNos(arvore, no, idx);
          removeChaveRec(arvore, no->filhos[idx], chave);
        }
      }
    }
  } else {
    contadorComp++;
    if (!no->filhos[0]) {
      contadorComp++;
      return;
    }
    int flag = (idx == no->total);
    contadorComp++;
    No *filho = no->filhos[idx];
    if (filho->total < arvore->ordem) {
      contadorComp++;
      rebalanceia(arvore, no, idx);
    }
    if (flag && idx > no->total) {
      contadorComp++;
      removeChaveRec(arvore, no->filhos[idx - 1], chave);
    } else {
      contadorComp++;
      removeChaveRec(arvore, no->filhos[idx], chave);
    }
  }
}

void removeChave(ArvoreB *arvore, int chave) {
  if (!arvore->raiz) {
    contadorComp++;
    return;
  }
  removeChaveRec(arvore, arvore->raiz, chave);
  if (arvore->raiz->total == 0) {
    contadorComp++;
    No *tmp = arvore->raiz;
    if (arvore->raiz->filhos[0]) {
      contadorComp++;
      arvore->raiz = arvore->raiz->filhos[0];
    } else {
      arvore->raiz = NULL;
    }
    free(tmp->chaves);
    free(tmp->filhos);
    free(tmp);
  }
}
