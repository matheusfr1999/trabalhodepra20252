#include <stdlib.h>
#include "arvore_rb.h"

// --- Protótipos de Funções Estáticas (Privadas ao Módulo) ---
static NoRB* criar_no(ArvoreRB* arvore, NoRB* pai, int valor);
static void balancear_insercao(ArvoreRB* arvore, NoRB* no, long long int* contador);
static void balancear_remocao(ArvoreRB* arvore, NoRB* no, long long int* contador);
static NoRB* localizarRB(ArvoreRB* arvore, int valor, long long int* contador);
static void rotacionarEsquerda(ArvoreRB* arvore, NoRB* no);
static void rotacionarDireita(ArvoreRB* arvore, NoRB* no);
static void transplantar(ArvoreRB* arvore, NoRB* u, NoRB* v);
static void liberar_no_recursivo(ArvoreRB* arvore, NoRB* no);


// --- Implementação das Funções Públicas ---

ArvoreRB* criar_arvore() {
    ArvoreRB *arvore = malloc(sizeof(ArvoreRB));
    
    // Cria o nó sentinela
    NoRB *nulo = malloc(sizeof(NoRB));
    nulo->cor = Preto;
    nulo->valor = 0;
    nulo->pai = NULL;
    nulo->esquerda = NULL;
    nulo->direita = NULL;
    
    arvore->nulo = nulo;
    arvore->raiz = arvore->nulo; // A árvore começa vazia

    return arvore;
}

void liberar_arvore(ArvoreRB* arvore) {
    if (arvore == NULL) return;
    liberar_no_recursivo(arvore, arvore->raiz);
    free(arvore->nulo); // Libera o sentinela
    free(arvore);     // Libera a struct principal
}

long long int adicionarRB(ArvoreRB* arvore, int valor) {
    long long int contador = 0;
    NoRB* y = arvore->nulo;
    NoRB* x = arvore->raiz;

    while (x != arvore->nulo) {
        contador++;
        y = x;
        if (valor < x->valor) {
            x = x->esquerda;
        } else if (valor > x->valor) {
            x = x->direita;
        } else {
            return 0; // Valor duplicado, sem esforço de inserção
        }
    }

    NoRB* z = criar_no(arvore, y, valor);
    z->cor = Vermelho;

    if (y == arvore->nulo) {
        arvore->raiz = z;
    } else if (z->valor < y->valor) {
        y->esquerda = z;
    } else {
        y->direita = z;
    }

    balancear_insercao(arvore, z, &contador);
    return contador;
}

long long int removerRB(ArvoreRB* arvore, int valor) {
    long long int contador = 0;
    NoRB* z = localizarRB(arvore, valor, &contador);

    if (z == arvore->nulo) {
        return 0; // Nó não encontrado
    }

    NoRB *y = z, *x;
    Cor cor_original_y = y->cor;

    if (z->esquerda == arvore->nulo) {
        contador++;
        x = z->direita;
        transplantar(arvore, z, z->direita);
    } else if (z->direita == arvore->nulo) {
        contador++;
        x = z->esquerda;
        transplantar(arvore, z, z->esquerda);
    } else {
        contador++;
        // Encontra o sucessor
        y = z->direita;
        while (y->esquerda != arvore->nulo) {
            contador++;
            y = y->esquerda;
        }
        cor_original_y = y->cor;
        x = y->direita;
        if (y->pai == z) {
            x->pai = y;
        } else {
            transplantar(arvore, y, y->direita);
            y->direita = z->direita;
            y->direita->pai = y;
        }
        transplantar(arvore, z, y);
        y->esquerda = z->esquerda;
        y->esquerda->pai = y;
        y->cor = z->cor;
    }
    free(z);

    if (cor_original_y == Preto) {
        balancear_remocao(arvore, x, &contador);
    }
    return contador;
}


// --- Implementação das Funções Privadas ---

static void liberar_no_recursivo(ArvoreRB* arvore, NoRB* no) {
    if (no != arvore->nulo) {
        liberar_no_recursivo(arvore, no->esquerda);
        liberar_no_recursivo(arvore, no->direita);
        free(no);
    }
}

static NoRB* criar_no(ArvoreRB* arvore, NoRB* pai, int valor) {
    NoRB* no = malloc(sizeof(NoRB));
    no->valor = valor;
    no->pai = pai;
    no->esquerda = arvore->nulo;
    no->direita = arvore->nulo;
    return no;
}

static NoRB* localizarRB(ArvoreRB* arvore, int valor, long long int* contador) {
    NoRB* no = arvore->raiz;
    while (no != arvore->nulo && valor != no->valor) {
        (*contador)++;
        if (valor < no->valor) {
            no = no->esquerda;
        } else {
            no = no->direita;
        }
    }
    return no;
}

static void balancear_insercao(ArvoreRB* arvore, NoRB* z, long long int* contador) {
    while (z->pai->cor == Vermelho) {
        (*contador)++;
        if (z->pai == z->pai->pai->esquerda) {
            NoRB* y = z->pai->pai->direita; // Tio
            if (y->cor == Vermelho) { // Caso 1
                z->pai->cor = Preto;
                y->cor = Preto;
                z->pai->pai->cor = Vermelho;
                z = z->pai->pai;
            } else {
                if (z == z->pai->direita) { // Caso 2
                    z = z->pai;
                    rotacionarEsquerda(arvore, z);
                }
                // Caso 3
                z->pai->cor = Preto;
                z->pai->pai->cor = Vermelho;
                rotacionarDireita(arvore, z->pai->pai);
            }
        } else { // Simétrico
            NoRB* y = z->pai->pai->esquerda; // Tio
            if (y->cor == Vermelho) { // Caso 1
                z->pai->cor = Preto;
                y->cor = Preto;
                z->pai->pai->cor = Vermelho;
                z = z->pai->pai;
            } else {
                if (z == z->pai->esquerda) { // Caso 2
                    z = z->pai;
                    rotacionarDireita(arvore, z);
                }
                // Caso 3
                z->pai->cor = Preto;
                z->pai->pai->cor = Vermelho;
                rotacionarEsquerda(arvore, z->pai->pai);
            }
        }
    }
    arvore->raiz->cor = Preto;
}

static void balancear_remocao(ArvoreRB* arvore, NoRB* x, long long int* contador) {
    while (x != arvore->raiz && x->cor == Preto) {
        (*contador)++;
        if (x == x->pai->esquerda) {
            NoRB* w = x->pai->direita; // Irmão
            if (w->cor == Vermelho) {
                w->cor = Preto;
                x->pai->cor = Vermelho;
                rotacionarEsquerda(arvore, x->pai);
                w = x->pai->direita;
            }
            if (w->esquerda->cor == Preto && w->direita->cor == Preto) {
                w->cor = Vermelho;
                x = x->pai;
            } else {
                if (w->direita->cor == Preto) {
                    w->esquerda->cor = Preto;
                    w->cor = Vermelho;
                    rotacionarDireita(arvore, w);
                    w = x->pai->direita;
                }
                w->cor = x->pai->cor;
                x->pai->cor = Preto;
                w->direita->cor = Preto;
                rotacionarEsquerda(arvore, x->pai);
                x = arvore->raiz;
            }
        } else { // Simétrico
            NoRB* w = x->pai->esquerda;
            if (w->cor == Vermelho) {
                w->cor = Preto;
                x->pai->cor = Vermelho;
                rotacionarDireita(arvore, x->pai);
                w = x->pai->esquerda;
            }
            if (w->direita->cor == Preto && w->esquerda->cor == Preto) {
                w->cor = Vermelho;
                x = x->pai;
            } else {
                if (w->esquerda->cor == Preto) {
                    w->direita->cor = Preto;
                    w->cor = Vermelho;
                    rotacionarEsquerda(arvore, w);
                    w = x->pai->esquerda;
                }
                w->cor = x->pai->cor;
                x->pai->cor = Preto;
                w->esquerda->cor = Preto;
                rotacionarDireita(arvore, x->pai);
                x = arvore->raiz;
            }
        }
    }
    x->cor = Preto;
}

static void rotacionarEsquerda(ArvoreRB* arvore, NoRB* x) {
    NoRB* y = x->direita;
    x->direita = y->esquerda;
    if (y->esquerda != arvore->nulo) {
        y->esquerda->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == arvore->nulo) {
        arvore->raiz = y;
    } else if (x == x->pai->esquerda) {
        x->pai->esquerda = y;
    } else {
        x->pai->direita = y;
    }
    y->esquerda = x;
    x->pai = y;
}

static void rotacionarDireita(ArvoreRB* arvore, NoRB* x) {
    NoRB* y = x->esquerda;
    x->esquerda = y->direita;
    if (y->direita != arvore->nulo) {
        y->direita->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == arvore->nulo) {
        arvore->raiz = y;
    } else if (x == x->pai->direita) {
        x->pai->direita = y;
    } else {
        x->pai->esquerda = y;
    }
    y->direita = x;
    x->pai = y;
}

static void transplantar(ArvoreRB* arvore, NoRB* u, NoRB* v) {
    if (u->pai == arvore->nulo) {
        arvore->raiz = v;
    } else if (u == u->pai->esquerda) {
        u->pai->esquerda = v;
    } else {
        u->pai->direita = v;
    }
    v->pai = u->pai;
}