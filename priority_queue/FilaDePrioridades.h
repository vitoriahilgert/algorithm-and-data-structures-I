#include "Node.h"

typedef struct FilaDePrioridades
{
    FilaDeVacinacao FV;
} Fila;

void cria(Fila *fila) {
    fila->FV = nullptr;
}

void insere(Fila *fila, int Idade) {
    FilaDeVacinacao FAux, Anterior;

    FAux = new struct Node;
    FAux->Info = Idade;

    if (fila->FV == nullptr) {
        FAux->Next = FAux;
        fila->FV = FAux;
    }  else {
        Anterior = fila->FV;
        if (FAux->Info > fila->FV->Info) {
            while(Anterior->Next != fila->FV) {
                Anterior = Anterior->Next;
            }
            FAux->Next = fila->FV;
            Anterior->Next = FAux;
            fila->FV = FAux;
        } else {
            while(Idade <= Anterior->Next->Info && Anterior->Next != fila->FV) {
                Anterior = Anterior->Next;
            }
            FAux->Next = Anterior->Next;
            Anterior->Next = FAux;
        }
    }
}

void retira(FilaDeVacinacao FV, int *X, bool *deuCerto) {
    FilaDeVacinacao Faux;

    if ((FV != nullptr)) {
        *X = FV->Info;

        if(FV->Next == FV) { // se a fila só tem um elemento
            delete FV;
            FV = nullptr;
        } 
        else {
            Faux = FV->Next;
            delete FV;
            FV = Faux;
        } 
    
        *deuCerto = true;
    } else *deuCerto = false;  
}

