#include <stdio.h>
//#include "tad-realocacao-de-elementos.c"
#include "tad-sem-realocacao-de-elementos.c"

// Protótipos de operadores 
void imprimirFila(Fila *);
int qtdeElementos(Fila *);
void juncaoElementos(Fila *, Fila *, Fila *, bool *);
void trocaElementos(Fila *, Fila *);

// Operadores não primitivos

// Imprime todos os elementos de uma pilha
void imprimirFila(Fila *fila) {
    int el;
    bool deuCerto;

    Fila aux;
    cria(&aux);

    while(!vazia(fila)) {
        retira(fila, &el, &deuCerto);
        printf("%d ", el);
        insere(&aux, &el, &deuCerto);
    }
    printf("\n");

    while(!vazia(&aux)) {
        retira(&aux, &el, &deuCerto);
        insere(fila, &el, &deuCerto);
    }
}

// Verifica quantos elementos uma fila possui
int qtdeElementos(Fila *fila) {
    int el, qtde = 0;
    bool deuCerto;

    Fila aux;
    cria(&aux);

    while(!vazia(fila)) {
        retira(fila, &el, &deuCerto);
        insere(&aux, &el, &deuCerto);
        qtde++;
    }

    while(!vazia(&aux)) {
        retira(&aux, &el, &deuCerto);
        insere(fila, &el, &deuCerto);
    }

    return qtde;
}

// Une todos os elementos de duas filas à uma terceira
void juncaoElementos(Fila *F1, Fila *F2, Fila *F3, bool *funcionou) {
    Fila aux;

    cria(F3);
    cria(&aux);

    int el, qtdeEl_f1, qtdeEl_f2;
    bool deuCerto;

    qtdeEl_f1 = qtdeElementos(F1);
    qtdeEl_f2 = qtdeElementos(F2);

    if (qtdeEl_f1 + qtdeEl_f2 > TAM) 
        *funcionou = false;
    else {
        while (!vazia(F1)) {
            retira(F1, &el, &deuCerto);
            insere(&aux, &el, &deuCerto);
            insere(F3, &el, &deuCerto);
        }

        while(!vazia(&aux)) {
            retira(&aux, &el, &deuCerto);
            insere(F1, &el, &deuCerto);
        }

        while (!vazia(F2)) {
            retira(F2, &el, &deuCerto);
            insere(&aux, &el, &deuCerto);
            insere(F3, &el, &deuCerto);
        }

        while(!vazia(&aux)) {
            retira(&aux, &el, &deuCerto);
            insere(F2, &el, &deuCerto);
        }

        *funcionou = true;

    }

}

// Troca os elementos de uma fila pelos da outra e vice-versa
void trocaElementos(Fila *F1, Fila *F2) {
    Fila aux;
    cria(&aux);

    int el;
    bool deuCerto;

    while (!vazia(F1)) {
        retira(F1, &el, &deuCerto);
        insere(&aux, &el, &deuCerto);
    }

    while (!vazia(F2)) {
        retira(F2, &el, &deuCerto);
        insere(F1, &el, &deuCerto);
    }

    while(!vazia(&aux)) {
        retira(&aux, &el, &deuCerto);
        insere(F2, &el, &deuCerto);
    }
 }
