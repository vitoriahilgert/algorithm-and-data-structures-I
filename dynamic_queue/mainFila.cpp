#include <stdio.h>
#include <iostream>
using namespace std;
#include "Fila.h"

// Protótipos de operadores 
void imprimirFila(Fila *);
int qtdeElementos(Fila *);
void juncaoElementos(Fila *, Fila *, Fila *);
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
        cout << el <<endl;
        insere(&aux, &el, &deuCerto);
    }

    while(!vazia(&aux)) {
        retira(&aux, &el, &deuCerto);
        insere(fila, &el, &deuCerto);
    }
}

// Verifica quantos elementos uma fila possui
int qtdeElementos(Fila *fila) {
    int el;
    int qtde = 0;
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
void juncaoElementos(Fila *F1, Fila *F2, Fila *F3) {
    Fila aux;

    cria(F3);
    cria(&aux);

    int el;
    int qtdeEl_f1, qtdeEl_f2;
    bool deuCerto;

    qtdeEl_f1 = qtdeElementos(F1);
    qtdeEl_f2 = qtdeElementos(F2);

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

// Protótipos de funções
void menu();
int digitaOpcao2();

int main() {
    menu();
    return 0;
}

// Função para testar os operadores primitivos e não primitivos
void menu() {
    // Declaração de variáveis locais
    int el; 
    int op = -1, op2, qtde; // op é a variável de escolha de operador, op2 é a variável de escolha de fila (1 ou 2)
    // el é para elemento da fila e qtde para o operador não primitivo de mostrar quantidade de elementos de uma fila
    bool deuCerto = false, isVazia, isCheia; // isVazia é para o operador primitivo de verificar se a fila está vazia e isCheia para verificar se está cheia

    // Criando as filas a serem utilizadas no menu
    Fila f1, f2;
    cria(&f1); 
    cria(&f2);

    // Criando a fila a ser usada no operador não primitivo de junção de elementos
    Fila f3;
    cria(&f3);

    while (op != 1) { 
        printf("\nOPERADORES:\n");
        printf("\n1 - FIM\n");
        printf("\n-> PRIMITIVOS:\n");
        printf("2 - Inserir elemento\n");
        printf("3- Remover elemento\n");
        printf("4 - Verificar se esta cheia\n");
        printf("5 - Verificar se esta vazia\n");
        printf("\n-> NAO PRIMITIVOS:\n");
        printf("6 - Imprimir fila\n");
        printf("7 - Mostra a quantidade de elementos\n");
        printf("8 - Faz juncao de duas filas\n");
        printf("9 - Troca os elementos de duas filas\n");
        printf("\nDigite o numero equivalente a opcao desejada: ");
        scanf("%d", &op);

        switch (op)
        {
            case 2:
                op2 = digitaOpcao2();  

                printf("Elemento que voce deseja inserir: ");
                scanf("%d", &el);          

                printf("\nInserindo elemento na Fila %d\n", op2);
                
                if (op2 == 1)
                    insere(&f1, &el, &deuCerto);
                else
                    insere(&f2, &el, &deuCerto);
                
                deuCerto ? printf("A insercao deu certo!\n") : printf("A insercao nao deu certo, fila cheia!\n");

                printf("\n");

                break;
            case 3:
                op2 = digitaOpcao2();

                printf("\nRetirando elemento da Fila %d\n", op2);

                if (op2 == 1)
                    retira(&f1, &el, &deuCerto);
                else
                    retira(&f2, &el, &deuCerto);

                deuCerto ? printf("A remocao deu certo e o elemento removido foi %d!\n", el) : printf("A remocao nao deu certo, fila vazia!\n");
                
                break;
            case 4:
                op2 = digitaOpcao2();

                printf("\nVerificando se a Fila %d esta Cheia\n", op2);

                if (op2 == 1)
                    isCheia = cheia(&f1);
                else
                    isCheia = cheia(&f2);

                isCheia ? printf("A fila %d esta cheia!\n", op2) : printf("A fila %d nao esta cheia!\n", op2);

                break;                
            case 5:
                op2 = digitaOpcao2();

                printf("\nVerificando se a Fila %d esta vazia\n", op2);

                if (op2 == 1)
                    isVazia = vazia(&f1);
                else
                    isVazia = vazia(&f2);

                isVazia ? printf("A fila %d esta vazia!\n", op2) : printf("A fila %d nao esta vazia!\n", op2);

                break;
            case 6:
                op2 = digitaOpcao2();

                printf("\nImprimindo Fila %d\n", op2);

                if (op2 == 1)
                    imprimirFila(&f1);
                else
                    imprimirFila(&f2);
                
                printf("\n");

                break;
            case 7:
                op2 = digitaOpcao2();

                printf("\nMostrando a quantidade de elementos da Fila%d\n", op2);

                if (op2 == 1)
                    qtde = qtdeElementos(&f1);
                else
                    qtde = qtdeElementos(&f2);

                printf("A Fila %d tem %d elemento(s)!\n", op2, qtde);

                break;
            case 8:
                printf("\nJuntando os elementos da Fila 1 e da Fila 2\n");

                juncaoElementos(&f1, &f2, &f3);

                printf("Imprimindo fila resultante: \n");
                imprimirFila(&f3);

                break;
            case 9:
                printf("\nTrocando os elementos da Fila 1 e da Fila 2\n");

                trocaElementos(&f1, &f2);

                printf("Elementos trocados!\n");

                break;

        }
    }
}

// Realiza a verificação de qual será a Fila utilizada pelos operadores do menu, com a restrição de opcao == 1 ou opcao == 2
// Retorna a opção
int digitaOpcao2 () {
    int op2 = -1;
    printf("\n");
    while (op2 != 1 && op2 != 2) {
        printf("Fila que voce deseja utilizar (digite 1 para Fila 1 e 2 para Fila 2): ");
        scanf("%d", &op2);
    }
    return op2;
}