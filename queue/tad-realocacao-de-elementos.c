// Bibliotecas
#include <stdbool.h>

// Constantes
#define TAM 7


// Estrutura de dados: fila com alocação sequencial e estática e com realocação de elementos
typedef struct F
{
    int elementos[TAM];
    int ultimo; 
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
        fila->ultimo++;
        fila->elementos[fila->ultimo] = *el;
        *deuCerto = true;
    }
}

// Retira o primeiro elemento da Fila
// Não tem valor de retorno, as modificações são feitas através do uso de ponteiros
void retira(Fila *fila, int *el, bool *deuCerto) {
    *deuCerto = false;

    if (!vazia(fila)) {
        *el = fila->elementos[0];
        
        for (int i = 0; i < fila->ultimo; i++) 
            fila->elementos[i] = fila->elementos[i+1];             

        fila->ultimo--;

        *deuCerto = true;

    }
}

// Verifica se uma fila está vazia através do campo último
// Retorna verdadeiro ou falso
bool vazia(Fila *fila) {
    bool isVazia = false;

    if (fila->ultimo == -1) 
        isVazia = true;

    return isVazia;
}

// Verifica se uma fila está cheia através do campo último
// Retorna verdadeiro ou falso
bool cheia(Fila *fila) {
    bool isCheia = false;

    if(fila->ultimo == TAM - 1) 
        isCheia = true;

    return isCheia;
}

// Cria uma Fila, setando seu a posição do último elemento como -1
// Não tem valor de retorno, as modificações são feitas através do uso de ponteiros
void cria(Fila *fila) {
    fila->ultimo = -1;
}


