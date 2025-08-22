// Autora: Vitória Hilgert Tomasel
// Data: 07-08/10/2023  

// Bibliotecas
#include <stdio.h>
#include <stdbool.h>

// Constantes
#define TAM 5

// Estrutura de armazenamento sequencial e estática
typedef struct P
{
    int elementos[TAM];
    int topo;
} Pilha;


// Protótipos de operadores
void empilha(Pilha *, int *, bool *);
void desempilha(Pilha *, int *, bool *);
bool vazia(Pilha);
bool cheia(Pilha);
void cria(Pilha *);

// Operadores primitivos

// Empilha, sem restrição de valor, um elemento na Pilha
// Não tem valor de retorno, as modificações são feitas através do uso de ponteiros
void empilha(Pilha *p, int *el, bool *deuCerto) {
    if (!cheia(*p)) {
        p->topo++;
        p->elementos[p->topo] = *el;
        *deuCerto = true;
    } else
        *deuCerto = false;
} 

// Desempilha o último elemento que entrou na Pilha
// Não tem valor de retorno, as modificações são feitas através do uso de ponteiros
void desempilha(Pilha *p, int *el, bool *deuCerto) {
    if (!vazia(*p)) {
        *el = p->elementos[p->topo];
        p->topo--;
        *deuCerto = true;
    } else
        *deuCerto = false;
}

// Cria uma Pilha, setando seu topo como -1
// Não tem valor de retorno, as modificações são feitas através do uso de ponteiros
void cria(Pilha *p) {
    p->topo = -1;
}

// Verifica se uma pilha está cheia através do dado topo
// Retorna verdadeiro ou falso
bool cheia(Pilha p) {
    bool isCheia = false;

    if (p.topo == TAM - 1)
        isCheia = true;

    return isCheia;
}

// Verifica se uma pilha está vazia através do dado topo
// Retorna verdadeiro ou falso
bool vazia(Pilha p) {
    bool isVazia = false;

    if (p.topo == -1)
        isVazia = true;

    return isVazia;
}
