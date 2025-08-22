#include "Node.h"

// Pilha implementada usando Alocação Encadeada
// Registro com os campos Topo e No, sendo No outro registro que contém os campos Info e Next
typedef struct P
{
    NodePtr Topo;   
} Pilha;

// Protótipos
void empilha(Pilha *, int, bool *);
void desempilha(Pilha *, int *, bool *);
bool cheia(Pilha *);
bool vazia(Pilha *);
void cria(Pilha *);

// Operadores Primitivos

// Empilha um elemento, desde que a Pilha não esteja cheia
void empilha(Pilha *pilha, int *X, bool *deuCerto) {  
    NodePtr Paux;

    if (cheia(pilha)) 
        *deuCerto = false;
    else {
        Paux = new struct Node;
        Paux->Info = *X;
        Paux->Next = pilha->Topo; // o next do novo nó aponta para o último elemento criar antes dele, que ainda está armazenado no campo topo da pilha
        pilha->Topo = Paux; // agora, podemos trocar o topo para o novo elemento empilhado
        *deuCerto = true;
    }
}

void desempilha(Pilha *pilha, int *X, bool *deuCerto) {
    NodePtr Paux;

    if (vazia(pilha))
        *deuCerto = false;
    else {
        Paux = pilha->Topo;

        *X = Paux->Info;

        pilha->Topo = Paux->Next;
        delete Paux;

        *deuCerto = true;
    }
}

bool cheia(Pilha *pilha) {
    return false;
}

bool vazia(Pilha *pilha) {
    if (pilha->Topo == nullptr)
        return true;
    else return false;
}

void cria(Pilha *pilha) {
    pilha->Topo = nullptr;
}
