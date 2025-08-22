using namespace std;
#include <string>
#include "Node.h"

typedef struct L {
    NodePtr Primeiro;
    NodePtr Atual;
} Lista;

// Protótipos de operadores primitivos
bool estaNaLista(Lista *, int);
void insere(Lista *, int *, bool *);
void retira(Lista *, int *, bool *);
void retira2(Lista *, int *, bool *); // fazendo do jeito sugerido pelo livro
bool vazia(Lista *);
bool cheia(Lista *);
void cria(Lista *);
void pegaOPrimeiro(Lista *, int *, bool *);
void pegaOProximo(Lista *, int *, bool *);

// Protótipo de um operador não primitivo que auxilia o retira2
void procuraX(Lista *, int, NodePtr, NodePtr, bool *);

// Operadores primitivos
void retira(Lista *lista, int *X, bool *deuCerto) {
    NodePtr LAux = lista->Primeiro, Anterior = nullptr;
    int el;
    bool temElemento;

    if(estaNaLista(lista, *X)) {
        *deuCerto = true;

        pegaOPrimeiro(lista, &el, &temElemento);

        if (temElemento && el == *X) 
            lista->Primeiro = (lista->Primeiro)->Next;
        else {
            pegaOProximo(lista, &el, &temElemento);
            while(temElemento) { // Não precisa da condição el <= *X porque *X estar na lista já garante isso (porque a lista é ordenada)
                // Avançando os ponteiros
                Anterior = LAux;
                LAux = LAux->Next;
                if (el == *X) {
                    Anterior->Next = LAux->Next;
                    Anterior = nullptr;
                    break;
                }        
            }
        }
        delete LAux;
        LAux = nullptr;

    } else 
        *deuCerto = false;
}

void procuraX(Lista *lista, int X, NodePtr Anterior, NodePtr LAux, bool *achou) {
    LAux = lista->Primeiro;
    Anterior = nullptr;
    bool temElemento;
    int el;
    *achou = false; // Deixando como falso até que se prove o contrário

    pegaOPrimeiro(lista, &el, &temElemento);

    while(temElemento && el <= X) {
        if (el == X) {
            *achou = true;
            break;
        }
        pegaOProximo(lista, &el, &temElemento);
        Anterior = LAux;
        LAux = LAux->Next;
    }
    Anterior = nullptr;

}

void retira2(Lista *lista, int *X, bool *deuCerto) {
    NodePtr LAux, Anterior;
    bool achou;

    procuraX(lista, *X, Anterior, LAux, &achou);

    if(achou) {
        *deuCerto = true;

        if (LAux != lista->Primeiro) 
            Anterior->Next = LAux->Next;
        else 
            lista->Primeiro = (lista->Primeiro)->Next;
        delete LAux;
        LAux = nullptr;
        Anterior = nullptr;
    }
    else *deuCerto = false;
}

void insere(Lista *lista, int *X, bool *deuCerto) {
    int el;
    bool temElemento;

    if (!cheia(lista) && !estaNaLista(lista, *X)) {
        *deuCerto = true;

        NodePtr LAux = lista->Primeiro, NewNode, Anterior = nullptr;
        NewNode = new struct Node;
        NewNode->Info = *X;

        if (vazia(lista)) { // Caso em que X deve ser inserido no início da lista e ela está vazia
            lista->Primeiro = NewNode;
            NewNode->Next = nullptr;
        } else{
            pegaOPrimeiro(lista, &el, &temElemento);
            while(temElemento) {
                Anterior = LAux;
                LAux = LAux->Next;
                pegaOProximo(lista, &el, &temElemento);
            }
            NewNode->Next = LAux;
            Anterior->Next = NewNode;
        }        
    } else *deuCerto = false;
}

bool estaNaLista(Lista *lista, int X) {
    int el;
    bool temElemento, achou = false;

    pegaOPrimeiro(lista, &el, &temElemento);

    while (temElemento) {
        if (el == X)
            achou = true;
        pegaOProximo(lista, &el, &temElemento);
    }

    return achou;

}

void cria(Lista *lista) {
    lista->Primeiro = nullptr;
}

bool vazia(Lista *lista) {
    if (lista->Primeiro == nullptr)
        return true;
    else return false;
}

bool cheia(Lista *lista) {
    return false;
}

void pegaOPrimeiro(Lista *lista, int *X, bool *temElemento) {
    if (vazia(lista))
        *temElemento = false;
    else {
        *X = lista->Primeiro->Info;
        lista->Atual = lista->Primeiro;
        *temElemento = true;
    }
}

void pegaOProximo(Lista *lista, int *X, bool *temElemento) {
    NodePtr LAux = (lista->Atual)->Next;

    if ((lista->Atual)->Next == nullptr)
        *temElemento = false;
    else {
        *X = LAux->Info;
        lista->Atual = LAux;
        *temElemento = true;
    }
}