#include <stdio.h>
#include "Node.h"

typedef struct F
{
    NodePtr primeiro;
    NodePtr ultimo;
} Fila;


// Protótipos de operadores primitivos
void insere(Fila *, int *, bool *);
void retira(Fila *, int *, bool *);
bool vazia(Fila *);
bool cheia(Fila *);
void cria(Fila *);

// Operadores primitivos
void insere(Fila *fila, int *X, bool *deuCerto) {
    NodePtr Faux = new Node;

    if (!cheia(fila)) {
        Faux->Info = *X;
        Faux->Next = nullptr;

        if (vazia(fila)) 
            fila->primeiro = Faux;
        else 
            (fila->ultimo)->Next = Faux;

        fila->ultimo = Faux;
        
        *deuCerto = true;
    } else *deuCerto = false;
}

void retira(Fila *fila, int *X, bool *deuCerto) {
    NodePtr Faux;

    if (!vazia(fila)) {
        *X = (fila->primeiro)->Info;

        if(vazia(fila)) {
            delete fila->primeiro;
            cria(fila);
        } 
        else {
            Faux = (fila->primeiro)->Next;
            delete fila->primeiro;
            fila->primeiro = Faux;
        } 
    
        *deuCerto = true;
    } else *deuCerto = false;  
}

void cria(Fila *fila) {
    fila->primeiro = nullptr;
    fila->ultimo = nullptr;
}

bool vazia(Fila *fila) {
    if (fila->primeiro == nullptr && fila->ultimo == nullptr)
        return true;
    else return false;
}

bool cheia(Fila *fila) {
    return false;
}