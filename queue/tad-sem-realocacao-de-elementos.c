// Bibliotecas
#include <stdbool.h>

// Constantes
#define TAM 7


// Estrutura de dados: fila com alocação sequencial e estática e sem realocação de elementos
typedef struct F
{
    int elementos[TAM];
    int primeiro;
    int ultimo;
    int qtdeEl;
} Fila;

// Protótipos dos operadores primitivos
void insere(Fila *, int *, bool *);
void retira(Fila *, int *, bool *);
bool vazia(Fila *);
bool cheia(Fila *);
void cria(Fila *);


// Operadores primitivos

// Insere um elemento no final da Fila
// Não tem valor de retorno, as modificações são feitas através do uso de ponteiros
void insere(Fila *fila, int *el, bool *deuCerto) {
    *deuCerto = false;

    if (!cheia(fila)) {
        fila->elementos[fila->ultimo] = *el; // Insere na posição último
        fila->qtdeEl++; // Incrementa a quantidade de elementos

        // Altera a posição último APÓS inserir
        if (fila->ultimo == TAM - 1) 
            fila->ultimo = 0;
        else
            fila->ultimo++; 

        *deuCerto = true;
    }
}

// Retira o primeiro elemento da Fila
// Não tem valor de retorno, as modificações são feitas através do uso de ponteiros
void retira(Fila *fila, int *el, bool *deuCerto) {
    *deuCerto = false;

    if (!vazia(fila)) {
        *el = fila->elementos[fila->primeiro];
        
        fila->qtdeEl--; // Decrementa a quantidade de elementos

        // Altera a posição primeiro
        if (fila->primeiro == TAM - 1)
            fila->primeiro = 0;
        else
            fila->primeiro++;

        *deuCerto = true;

    }
}

// Verifica se uma fila está vazia através da sua quantidade de elementos
// Retorna verdadeiro ou falso
bool vazia(Fila *fila) {
    bool isVazia = false;

    if (fila->qtdeEl == 0) 
        isVazia = true;

    return isVazia;
}

// Verifica se uma fila está cheia através da sua quantidade de elementos
// Retorna verdadeiro ou falso
bool cheia(Fila *fila) {
    bool isCheia = false;

    if(fila->qtdeEl == TAM) 
        isCheia = true;

    return isCheia;
}

// Cria uma Fila
// Não tem valor de retorno, as modificações são feitas através do uso de ponteiros
void cria(Fila *fila) {
    fila->qtdeEl = 0;    
    fila->ultimo = 0;
    fila->primeiro = 0;
}


