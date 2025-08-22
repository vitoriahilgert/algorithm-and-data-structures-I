#include <stdio.h>
#include <iostream>
using namespace std;
#include "FilaDePrioridades.h"


// Imprime todos os elementos de uma pilha
void imprimirFila(Fila fila) {

    FilaDeVacinacao P = fila.FV;
    int cont = 0;

    while (cont < 20) {
        cout << P->Info << endl;
        P = P->Next;
        cont++;        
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
    int op = -1, op2; // op é a variável de escolha de operador, op2 é a variável de escolha de fila (1 ou 2)
    // el é para elemento da fila e qtde para o operador não primitivo de mostrar quantidade de elementos de uma fila
    // Criando as filas a serem utilizadas no menu
    Fila f1, f2;
    f1.FV = nullptr;
    f2.FV = nullptr; 

    /*
    f1.FV = new struct Node;
    f1.FV->Info = 35;
    f1.FV->Next = f1.FV; 
    */

    bool deuCerto;

    while (op != 1) { 
        printf("\nOPERADORES:\n");
        printf("\n1 - FIM\n");
        printf("\n-> PRIMITIVOS:\n");
        printf("2 - Inserir elemento\n");
        printf("3- Remover elemento\n");
        printf("\n-> NAO PRIMITIVOS:\n");
        printf("6 - Imprimir fila\n");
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
                    insere(&f1, el);
                else
                    insere(&f2, el);
                
                //deuCerto ? printf("A insercao deu certo!\n") : printf("A insercao nao deu certo, fila cheia!\n");

                printf("\n");

                break;
            case 3:
                op2 = digitaOpcao2();

                printf("\nRetirando elemento da Fila %d\n", op2);

                if (op2 == 1)
                    retira(f1.FV, &el, &deuCerto);
                else
                    retira(f2.FV, &el, &deuCerto);

                deuCerto ? printf("A remocao deu certo e o elemento removido foi %d!\n", el) : printf("A remocao nao deu certo, fila vazia!\n");
                
                break;
            case 6:
                op2 = digitaOpcao2();

                printf("\nImprimindo Fila %d\n", op2);

                if (op2 == 1)
                    imprimirFila(f1);
                else
                    imprimirFila(f2);
                
                printf("\n");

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