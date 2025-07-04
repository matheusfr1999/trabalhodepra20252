#include <stdlib.h>
#include <stdio.h>
#include "arvore_rb.h"

int contadorCompRB = 0;
int contadorRotacao = 0;

ArvoreRB* criar() {
    ArvoreRB *arvore = malloc(sizeof(ArvoreRB));
    arvore->nulo = NULL;
    arvore->raiz = NULL;

    arvore->nulo = criarNoRB(arvore, NULL, 0);
    arvore->nulo->cor = Preto;

    return arvore;
}

int vazia(ArvoreRB* arvore) {
    return arvore->raiz == NULL;
}

NoRB* criarNoRB(ArvoreRB* arvore, NoRB* pai, int valor) {
    NoRB* no = malloc(sizeof(NoRB));

    no->pai = pai;    
    no->valor = valor;
    no->direita = arvore->nulo;
    no->esquerda = arvore->nulo;

    return no;
}

NoRB* adicionarNo(ArvoreRB* arvore, NoRB* no, int valor) {
    if (valor > no->valor) {
        contadorCompRB++;
        if (no->direita == arvore->nulo) {
            contadorCompRB++;
            no->direita = criarNoRB(arvore, no, valor);     
            no->direita->cor = Vermelho;       

            return no->direita;
        } else {
            contadorCompRB++;
            return adicionarNo(arvore, no->direita, valor);
        }
    } else {
        contadorCompRB++;
        if (no->esquerda == arvore->nulo) {
            contadorCompRB++;
            no->esquerda = criarNoRB(arvore, no, valor);
            no->esquerda->cor = Vermelho;

            return no->esquerda;
        } else {
            contadorCompRB++;
            return adicionarNo(arvore, no->esquerda, valor);
        }
    }
}

NoRB* adicionar(ArvoreRB* arvore, int valor) {
    if (vazia(arvore)) {
        contadorCompRB++;
        arvore->raiz = criarNoRB(arvore, arvore->nulo, valor);
        arvore->raiz->cor = Preto;

        return arvore->raiz;
    } else {
        contadorCompRB++;
        NoRB* no = adicionarNo(arvore, arvore->raiz, valor);
        balancear(arvore, no);

        return no;
    }
}

NoRB* localizar(ArvoreRB* arvore, int valor) {
    if (!vazia(arvore)) {
        contadorCompRB++;
        NoRB* no = arvore->raiz;

        while (no != arvore->nulo) {
            contadorCompRB++;
            if (no->valor == valor) {
                return no;
            } else {
                contadorCompRB++;
                no = valor < no->valor ? no->esquerda : no->direita;
            }
        }
    }

    return NULL;
}

void balancear(ArvoreRB* arvore, NoRB* no) {
    while (no->pai->cor == Vermelho) {
        if (no->pai == no->pai->pai->esquerda) {
            contadorCompRB++;
            NoRB*tio = no->pai->pai->direita;

            if (tio->cor == Vermelho) {
                contadorCompRB++;
                tio->cor = Preto; //Caso 1
                no->pai->cor = Preto; 

                no->pai->pai->cor = Vermelho; //Caso 1
                no = no->pai->pai; //Caso 1
            } else {
                contadorCompRB++;
                if (no == no->pai->direita) {
                    contadorCompRB++;
                    no = no->pai; //Caso 2
                    rotacionarEsquerda(arvore, no); //Caso 2
                } else {
                    contadorCompRB++;
                    no->pai->cor = Preto; 
                    no->pai->pai->cor = Vermelho; //Caso 3
                    rotacionarDireita(arvore, no->pai->pai); //Caso 3
                }
            }
        } else {
            contadorCompRB++;
            NoRB*tio = no->pai->pai->esquerda;

            if (tio->cor == Vermelho) {
                contadorCompRB++;
                tio->cor = Preto; //Caso 1
                no->pai->cor = Preto; 

                no->pai->pai->cor = Vermelho; //Caso 1
                no = no->pai->pai; //Caso 1
            } else {
                if (no == no->pai->esquerda) {
                    contadorCompRB++;
                    no = no->pai; //Caso 2
                    rotacionarDireita(arvore, no); //Caso 2
                } else {
                    contadorCompRB++;
                    no->pai->cor = Preto; 
                    no->pai->pai->cor = Vermelho; //Caso 3
                    rotacionarEsquerda(arvore, no->pai->pai); //Caso 3
                }
            }
        }
    }
    arvore->raiz->cor = Preto; //Conserta possível quebra regra 2
}

void rotacionarEsquerda(ArvoreRB* arvore, NoRB* no) {
    contadorRotacao++;
    NoRB* direita = no->direita;
    no->direita = direita->esquerda; 

    if (direita->esquerda != arvore->nulo) {
        contadorCompRB++;
        direita->esquerda->pai = no;
    }

    direita->pai = no->pai;

    if (no->pai == arvore->nulo) {
        contadorCompRB++;
        arvore->raiz = direita;
    } else if (no == no->pai->esquerda) {
        contadorCompRB++;
        no->pai->esquerda = direita;
    } else {
        contadorCompRB++;
        no->pai->direita = direita;
    }

    direita->esquerda = no;
    no->pai = direita;
}

void rotacionarDireita(ArvoreRB* arvore, NoRB* no) {
    contadorRotacao++;
    NoRB* esquerda = no->esquerda;
    no->esquerda = esquerda->direita;

    if (esquerda->direita != arvore->nulo) {
        contadorCompRB++;
        esquerda->direita->pai = no;
    }

    esquerda->pai = no->pai;

    if (no->pai == arvore->nulo) {
        contadorCompRB++;
        arvore->raiz = esquerda;
    } else if (no == no->pai->esquerda) {
        contadorCompRB++;
        no->pai->esquerda = esquerda;
    } else {
        contadorCompRB++;
        no->pai->direita = esquerda;
    }

    esquerda->direita = no;
    no->pai = esquerda;
}
void remover(ArvoreRB* arvore, int valor) {
    NoRB* z = localizar(arvore, valor);
    if (z == NULL) return;

    NoRB* y = z;
    NoRB* x;
    Cor yCorOriginal = y->cor;

    if (z->esquerda == arvore->nulo) {
        contadorCompRB++;
        x = z->direita;
        transplantar(arvore, z, z->direita);
    } else if (z->direita == arvore->nulo) {
        contadorCompRB += 2;
        x = z->esquerda;
        transplantar(arvore, z, z->esquerda);
    } else {
        contadorCompRB += 2;
        y = minimo(arvore, z->direita);
        yCorOriginal = y->cor;
        x = y->direita;

        if (y->pai == z) {
            contadorCompRB++;
            x->pai = y;
        } else {
            contadorCompRB++;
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

    if (yCorOriginal == Preto)
        balancearRemocao(arvore, x);
}

void transplantar(ArvoreRB* arvore, NoRB* u, NoRB* v) {
    if (u->pai == arvore->nulo) {
        contadorCompRB++;
        arvore->raiz = v;
    } else if (u == u->pai->esquerda) {
        contadorCompRB++;
        u->pai->esquerda = v;
    } else {
        contadorCompRB++;
        u->pai->direita = v;
    }
    v->pai = u->pai;
}

NoRB* minimo(ArvoreRB* arvore, NoRB* no) {
    while (no->esquerda != arvore->nulo) {
        contadorCompRB++;
        no = no->esquerda;
    }
    return no;
}

void balancearRemocao(ArvoreRB* arvore, NoRB* x) {
    while (x != arvore->raiz && x->cor == Preto) {
        if (x == x->pai->esquerda) {
            NoRB* w = x->pai->direita;

            if (w->cor == Vermelho) {
                contadorCompRB++;
                w->cor = Preto;
                x->pai->cor = Vermelho;
                rotacionarEsquerda(arvore, x->pai);
                w = x->pai->direita;
            }

            if (w->esquerda->cor == Preto && w->direita->cor == Preto) {
                contadorCompRB++;
                w->cor = Vermelho;
                x = x->pai;
            } else {
                if (w->direita->cor == Preto) {
                    contadorCompRB++;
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
        } else {
            NoRB* w = x->pai->esquerda;

            if (w->cor == Vermelho) {
                contadorCompRB++;
                w->cor = Preto;
                x->pai->cor = Vermelho;
                rotacionarDireita(arvore, x->pai);
                w = x->pai->esquerda;
            }

            if (w->direita->cor == Preto && w->esquerda->cor == Preto) {
                contadorCompRB++;
                w->cor = Vermelho;
                x = x->pai;
            } else {
                if (w->esquerda->cor == Preto) {
                    contadorCompRB++;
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
