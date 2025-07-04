#ifndef RBTREE_H
#define RBTREE_H

extern int contadorCompRB;
extern int contadorRotacao;

typedef enum coloracao{
    Vermelho,
    Preto
} Cor;

typedef struct noRB {
    struct noRB* pai;
    struct noRB* esquerda;
    struct noRB* direita;
    Cor cor;
    int valor;
} NoRB;

typedef struct arvoreRB {
    struct noRB* raiz;
    struct noRB* nulo;
} ArvoreRB;

ArvoreRB* criar();
int vazia(ArvoreRB*);
NoRB* criarNoRB(ArvoreRB*, NoRB*, int);
NoRB* adicionarNoRB(ArvoreRB*, NoRB*, int);
NoRB* adicionar(ArvoreRB*, int);
NoRB* localizar(ArvoreRB* ArvoreRB, int valor);
void balancear(ArvoreRB*, NoRB*);
void rotacionarEsquerda(ArvoreRB*, NoRB*);
void rotacionarDireita(ArvoreRB*, NoRB*);
void remover(ArvoreRB* arvore, int valor);
void balancearRemocao(ArvoreRB* arvore, NoRB* x);
void transplantar(ArvoreRB* arvore, NoRB* u, NoRB* v);
NoRB* minimo(ArvoreRB* arvore, NoRB* no);


#endif