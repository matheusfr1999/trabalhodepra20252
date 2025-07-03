#ifndef ARVORE_RB_H
#define ARVORE_RB_H

#include <stdio.h> // Para FILE* se necessário futuramente

// --- Definições Públicas ---

typedef enum { Vermelho, Preto } Cor;

// Declarações antecipadas para evitar dependência circular
typedef struct NoRB NoRB;
typedef struct ArvoreRB ArvoreRB;

// Estrutura do Nó
struct NoRB {
    int valor;
    Cor cor;
    NoRB *pai;
    NoRB *esquerda;
    NoRB *direita;
};

// Estrutura que encapsula a Árvore
struct ArvoreRB {
    NoRB *raiz;
    NoRB *nulo; // Nó sentinela
};


// --- Protótipos das Funções Públicas ---

/**
 * @brief Cria e inicializa uma nova estrutura de Árvore Rubro-Negra.
 * @return Um ponteiro para a nova árvore.
 */
ArvoreRB* criar_arvore();

/**
 * @brief Libera toda a memória alocada por uma árvore.
 * @param arvore A árvore a ser liberada.
 */
void liberar_arvore(ArvoreRB* arvore);

/**
 * @brief Adiciona um novo nó com o valor especificado na árvore.
 * @param arvore A árvore onde o valor será inserido.
 * @param valor O valor a ser inserido.
 * @return O número de iterações (esforço) para a inserção.
 */
long long int adicionarRB(ArvoreRB* arvore, int valor);

/**
 * @brief Remove um nó com o valor especificado da árvore.
 * @param arvore A árvore de onde o valor será removido.
 * @param valor O valor a ser removido.
 * @return O número de iterações (esforço) para a remoção.
 */
long long int removerRB(ArvoreRB* arvore, int valor);

#endif // ARVORE_RB_H