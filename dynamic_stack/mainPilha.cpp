// Autora: Vitória Hilgert Tomasel
// Data: 07-08/10/2023  

// Bibliotecas e arquivos incluídos
#include <stdio.h>
#include <stdbool.h>
#include "Pilha.h"

// Protótipos de funções e operadores não primitivos
void menu();
void imprimirPilha(Pilha);
int retornaTopo(Pilha, bool *);
int qtdeElementos(Pilha);
bool isIgual(Pilha, Pilha);
int digitaOpcao2();

int main() {
    menu(); // Chama a função menu, que contém todo o necessário para o teste dos operadores primitivos e não primitivos
    return 0;
}

/*
Nos operadores não primitivos em que modifiquei as pilhas para verificar algo nelas, não seria necessário retorná-las
a seu estado anterior à chamada do operador, pois a mudança feita nelas dentro do operador não é efetivada fora do mesmo,
já que as pilhas não foram passadas por parâmetro como ponteiro.
Porém, decidi realizar esse passo extra mesmo assim, para treinar a habilidade de mexer em pilhas usando os operadores primitivos.
*/

// Imprime todos os elementos de uma pilha
// Não há valor de retorno
void imprimirPilha(Pilha pilha) {
    int el;
    bool deuCerto;

    Pilha aux; 
    cria(&aux);

    if (vazia(&pilha))
        printf("A pilha esta vazia.\n");
    else {
        while(!vazia(&pilha)) {
        desempilha(&pilha, &el, &deuCerto);
        printf("%d\n", el);
        empilha(&aux, &el, &deuCerto);
        }

        while(!vazia(&aux)) {
            desempilha(&aux, &el, &deuCerto);
            empilha(&pilha, &el, &deuCerto);
        }

    }

}

// Verifica qual o elemento do topo de uma pilha
// Retorna o elemento do topo
int retornaTopo(Pilha pilha, bool *deuCerto) {
    bool desempilhou, empilhou;
    int el;

    *deuCerto = false;

    desempilha(&pilha, &el, &desempilhou);
    if (desempilhou) {
        empilha(&pilha, &el, &empilhou);
        if (empilhou)
            *deuCerto = true;
    }
    return el;     
}

// Verifica a quantidade de elementos inseridos em uma pilha
// Retorna essa quantidade
int qtdeElementos (Pilha pilha) {
    int el, qtde = 0;
    bool deuCerto;
    Pilha aux;
    cria(&aux);

    while(!vazia(&pilha)) {
        desempilha(&pilha, &el, &deuCerto);
        empilha(&aux, &el, &deuCerto);
        qtde++;
    }

    while(!vazia(&aux)) {
        desempilha(&aux, &el, &deuCerto);
        empilha(&pilha, &el, &deuCerto);
    }

    return qtde;
}

// Verifica se duas pilhas são iguais, tanto em tamanho quanto em seus elementos e ordem
// Retorna verdadeiro ou falso
bool isIgual (Pilha p1, Pilha p2) {
    Pilha aux_p1, aux_p2;
    int el_p1, el_p2;
    bool deuCerto, isIgual = true;

    cria(&aux_p1);
    cria(&aux_p2);

    while(!vazia(&p1) && !vazia(&p2)) {
        desempilha(&p1, &el_p1, &deuCerto);
        empilha(&aux_p1, &el_p1, &deuCerto);

        desempilha(&p2, &el_p2, &deuCerto);
        empilha(&aux_p2, &el_p2, &deuCerto);

        if (el_p1 != el_p2) {
            isIgual = false;
            break;
        }
    }

    if (isIgual) {
        if ( (!vazia(&p1) && vazia(&p2)) || (vazia(&p1) && !vazia(&p2)) ) {
            isIgual = false;
        }
    }

    while(!vazia(&aux_p1)) {
        desempilha(&aux_p1, &el_p1, &deuCerto);
        empilha(&p1, &el_p1, &deuCerto);
    }

    while(!vazia(&aux_p2)) {
        desempilha(&aux_p2, &el_p2, &deuCerto);
        empilha(&p2, &el_p2, &deuCerto);
    }

    return isIgual;
        
}

// Realiza a verificação de qual será a pilha utilizada pelos operadores do menu, com a restrição de opcao == 1 ou opcao == 2
// Retorna a opção
int digitaOpcao2 () {
    int op2 = -1;
    printf("\n");
    while (op2 != 1 && op2 != 2) {
        printf("Pilha que voce deseja utilizar (digite 1 para Pilha 1 e 2 para Pilha 2): ");
        scanf("%d", &op2);
    }
    return op2;
}

// Função para testar os operadores primitivos e não primitivos
void menu() {
    // Declaração de variáveis locais 
    int op = -1, op2, el, qtde; // op é a variável de escolha de operador, op2 é a variável de escolha de pilha (1 ou 2)
    // el é para elemento da pilha e qtde para o operador não primitivo de mostrar quantidade de elementos de uma pilha
    bool deuCerto = false, isVazia, isCheia, isIguais; 

    // Criando as pilhas a serem utilizadas no menu
    Pilha p1, p2;
    cria(&p1); 
    cria(&p2);

    while (op != 1) {
 
        printf("\nOPERADORES:\n");
        printf("\n1 - FIM\n");
        printf("\n-> PRIMITIVOS:\n");
        printf("2 - Empilhar\n");
        printf("3- Desempilhar\n");
        printf("4 - Verificar se esta cheia\n");
        printf("5 - Verificar se esta vazia\n");
        printf("\n-> NAO PRIMITIVOS:\n");
        printf("6 - Imprimir pilha\n");
        printf("7 - Retorna o elemento do topo da pilha\n");
        printf("8 - Mostra a quantidade de elementos\n");
        printf("9 - Retorna se duas pilhas sao iguais\n");
        printf("\nDigite o numero equivalente a opcao desejada: ");
        scanf("%d", &op);

        switch (op)
        {
            case 2:
                op2 = digitaOpcao2();  

                printf("Elemento que voce deseja empilhar: ");
                scanf("%d", &el);          

                printf("\nEmpilhando Pilha %d\n", op2);
                
                if (op2 == 1)
                    empilha(&p1, &el, &deuCerto);
                else
                    empilha(&p2, &el, &deuCerto);
                
                deuCerto ? printf("O empilhamento deu certo!\n") : printf("O empilhamento nao deu certo, pilha cheia!\n");

                printf("\n");

                break;
            case 3:
                op2 = digitaOpcao2();

                printf("\nDesempilhando Pilha %d\n", op2);

                if (op2 == 1)
                    desempilha(&p1, &el, &deuCerto);
                else
                    desempilha(&p2, &el, &deuCerto);

                deuCerto ? printf("O desempilhamento deu certo e o elemento desempilhado foi %d!\n", el) : printf("O desempilhamento nao deu certo, pilha vazia!\n");
                
                break;
            case 4:
                op2 = digitaOpcao2();

                printf("\nVerificando se a Pilha %d esta Cheia\n", op2);

                if (op2 == 1)
                    isCheia = cheia(&p1);
                else
                    isCheia = cheia(&p2);

                isCheia ? printf("A pilha %d esta cheia!\n", op2) : printf("A Pilha %d nao esta cheia!\n", op2);

                break;                
            case 5:
                op2 = digitaOpcao2();

                printf("\nVerificando se a Pilha %d esta vazia\n", op2);

                if (op2 == 1)
                    isVazia = vazia(&p1);
                else
                    isVazia = vazia(&p2);

                isVazia ? printf("A pilha %d esta vazia!\n", op2) : printf("A Pilha %d nao esta vazia!\n", op2);

                break;
            case 6:
                op2 = digitaOpcao2();

                printf("\nImprimindo Pilha %d\n", op2);

                if (op2 == 1)
                    imprimirPilha(p1);
                else
                    imprimirPilha(p2);
                
                printf("\n");

                break;
            case 7:
                op2 = digitaOpcao2();

                printf("\nRetornando o elemento do topo da Pilha %d\n", op2);

                if (op2 == 1)
                    el = retornaTopo(p1, &deuCerto);
                else
                    el = retornaTopo(p2, &deuCerto);

                deuCerto ? printf("O valor do topo da Pilha %d e %d!\n", op2, el) : printf("A operacao nao deu certo, pilha vazia!\n");

                break;
            case 8:
                op2 = digitaOpcao2();

                printf("\nMostrando a quantidade de elementos da Pilha %d\n", op2);

                if (op2 == 1)
                    qtde = qtdeElementos(p1);
                else
                    qtde = qtdeElementos(p2);

                printf("A Pilha %d tem %d elementos!\n", op2, qtde);
                
                break;
            case 9:
                printf("\nVerificando se a Pilha 1 e a Pilha 2 sao iguais\n");

                isIguais = isIgual(p1, p2);

                isIguais ? printf("Sao iguais!\n") : printf("Nao sao iguais!\n");

                break;

        }
    }
}
