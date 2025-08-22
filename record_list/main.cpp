// Autora: Vitória Hilgert Tomasel
// Data: 05/11/2023 

#include <stdio.h>
#include "ListaCadastral.h"

// Protótipos de operadores não primitivos
void imprimeLista(Lista *);
void interseccaoListas(Lista *, Lista *, Lista *);
int posicaoElemento(Lista *, int);
void somenteEmL2(Lista *, Lista *, Lista *); 
void destroi(Lista *);

// Protótipos de funções relacionadas à interface
void menu();
int digitaOpcao2();

int main() {
    menu(); // Chama a função menu, que contém todo o necessário para o teste dos operadores primitivos e não primitivos
    return 0;
}

// Operadores não primitivos
void imprimeLista(Lista *lista) {
    int X;
    bool temElemento;

    pegaOPrimeiro(lista, &X, &temElemento);

    while (temElemento) {
        printf("%d\n", X);
        pegaOProximo(lista, &X, &temElemento);
    }
}

void interseccaoListas(Lista *L1, Lista *L2, Lista *L3) {
    cria(L3);

    int X;
    bool temElemento, deuCerto;

    pegaOPrimeiro(L1, &X, &temElemento);

    while (temElemento) {
        if (estaNaLista(L2, X)) 
            insere(L3, &X, &deuCerto);

        pegaOProximo(L1, &X, &temElemento);
    }
}

// Ao invés de retornar 0, decidi retornar -1 para se adequar ao padrão das linguagens C e C++
int posicaoElemento(Lista *lista, int X) {
    int el, posicao = 0;
    bool temElemento;

    pegaOPrimeiro(lista, &el, &temElemento);

    if (!estaNaLista(lista, X))
        return -1;
    else {
        while (temElemento) {
            if (el == X) 
                break;
            pegaOProximo(lista, &el, &temElemento);
            posicao++;
        }

        return posicao;
    }
}

// Cria uma lista com os elementos que estão em L2 mas não estão em L1
void somenteEmL2(Lista *L1, Lista *L2, Lista *L3) {
    int X;
    bool temElemento, deuCerto;

    pegaOPrimeiro(L2, &X, &temElemento);

    while (temElemento) {
        if(!estaNaLista(L1, X))
            insere(L3, &X, &deuCerto);
    }
}

// Destrói todos os nós da lista
// Sem valor de retorno
void destroi(Lista *lista) {
    int X;
    bool temElemento, deuCerto;

    pegaOPrimeiro(lista, &X, &temElemento);

    while(temElemento) {
        retira(lista, &X, &deuCerto);
        pegaOProximo(lista, &X, &temElemento);
    }
}


// Realiza a verificação de qual será a pilha utilizada pelos operadores do menu, com a restrição de opcao == 1 ou opcao == 2
// Retorna a opção
int digitaOpcao2 () {
    int op2 = -1;
    printf("\n");
    while (op2 != 1 && op2 != 2) {
        printf("Lista que voce deseja utilizar (digite 1 para Lista 1 e 2 para Lista 2): ");
        scanf("%d", &op2);
    }
    return op2;
}

// Função para testar os operadores primitivos e não primitivos
void menu() {
    // Declaração de variáveis locais 
    int op = -1, op2, el, posicao; // op é a variável de escolha de operador, op2 é a variável de escolha de pilha (1 ou 2)
    // el é para elemento da pilha e qtde para o operador não primitivo de mostrar quantidade de elementos de uma pilha
    bool deuCerto = false, temElemento, isVazia, isCheia, achou; 

    // Criando as listas a serem utilizadas no menu
    Lista L1, L2;
    cria(&L1); 
    cria(&L2);

    // Criando a lista a ser usada em alguns operadores não primitivos (10 e 12)
    Lista L3;
    cria(&L3);

    while (op != 1) {
 
        printf("\nOPERADORES:\n");
        printf("\n1 - FIM\n");
        printf("\n-> PRIMITIVOS:\n");
        printf("2 - Inserir\n");
        printf("3- Retirar\n");
        printf("4 - Verificar se esta cheia\n");
        printf("5 - Verificar se esta vazia\n");
        printf("6 - Pegar o primeiro elemento\n");
        printf("7 - Pegar o proximo elemento\n");
        printf("8 - Verificar se um elemento esta na lista\n");
        printf("\n-> NAO PRIMITIVOS:\n");
        printf("9 - Imprimir lista\n");
        printf("10 - Fazer a interseccao entre duas listas\n");
        printf("11 - Retornar a posicao de um elemento\n");
        printf("12 - Faz a diferenca simetrica entre duas listas\n");
        printf("\nDigite o numero equivalente a opcao desejada: ");
        scanf("%d", &op);

        switch (op)
        {
            case 2:
                op2 = digitaOpcao2();  

                printf("Elemento que voce deseja inserir: ");
                scanf("%d", &el);          

                printf("\nInserindo elemento %d\n", el);
                
                if (op2 == 1)
                    insere(&L1, &el, &deuCerto);
                else
                    insere(&L2, &el, &deuCerto);
                
                deuCerto ? printf("A insercao deu certo!\n") : printf("A insercao nao deu certo, lista cheia!\n");

                printf("\n");

                break;
            case 3:
                op2 = digitaOpcao2();

                printf("\nRemovendo elemento %d\n", op2);

                printf("Elemento que voce deseja remover: ");
                scanf("%d", &el);

                if (op2 == 1)
                    retira(&L1, &el, &deuCerto);
                else
                    retira(&L2, &el, &deuCerto);

                deuCerto ? printf("A remocao deu certo\n") : printf("A remocao nao deu certo!\n");
                
                break;
            case 4:
                op2 = digitaOpcao2();

                printf("\nVerificando se a lista %d esta Cheia\n", op2);

                if (op2 == 1)
                    isCheia = cheia(&L1);
                else
                    isCheia = cheia(&L2);

                isCheia ? printf("A lista %d esta cheia!\n", op2) : printf("A lista %d nao esta cheia!\n", op2);

                break;                
            case 5:
                op2 = digitaOpcao2();

                printf("\nVerificando se a lista %d esta vazia\n", op2);

                if (op2 == 1)
                    isVazia = vazia(&L1);
                else
                    isVazia = vazia(&L2);

                isVazia ? printf("A lista %d esta vazia!\n", op2) : printf("A lista %d nao esta vazia!\n", op2);

                break;
            case 6:
                op2 = digitaOpcao2();

                printf("\nPegando o primeiro elemento\n");

                if (op2 == 1)
                    pegaOPrimeiro(&L1, &el, &temElemento);
                else
                    pegaOPrimeiro(&L2, &el, &temElemento);
                
                temElemento ? printf("%d\n", el) : printf("Nao ha elemento\n");

                break;
            case 7:
                op2 = digitaOpcao2();

                printf("\nPegando o proximo elemento\n");

                if (op2 == 1)
                    pegaOProximo(&L1, &el, &temElemento);
                else
                    pegaOProximo(&L2, &el, &temElemento);
                
                temElemento ? printf("%d\n", el) : printf("Nao ha proximo elemento\n");

                break;
            case 8:
                op2 = digitaOpcao2();

                printf("\nVerificando se um elemento esta na lista %d\n", op2);

                printf("Elemento que voce deseja verificar: ");
                scanf("%d", &el);  

                if (op2 == 1)
                    achou = estaNaLista(&L1, el);
                else
                    achou = estaNaLista(&L2, el);

                achou ? printf("O elemento %d esta na lista %d!\n", el, op2) : printf("O elemento %d nao esta na lista %d\n", el, op2);

                break;
            case 9:
                op2 = digitaOpcao2();

                printf("\nImprimindo lista %d\n", op2);

                if (op2 == 1)
                    imprimeLista(&L1);
                else
                    imprimeLista(&L2);
                
                printf("\n");
                
                break;
            case 10:
                printf("\nFazendo interseccao entre lista 1 e lista 2\n");

                interseccaoListas(&L1, &L2, &L3);

                printf("Imprimindo lista resultante: \n");
                imprimeLista(&L3);
                delete &L3;

                break;
            case 11:
                op2 = digitaOpcao2();

                printf("\nRetornando a posicao de um elemento %d\n", op2);

                printf("Elemento que voce deseja verificar: ");
                scanf("%d", &el);  

                if (op2 == 1)
                    posicao = posicaoElemento(&L1, el);
                else
                    posicao = posicaoElemento(&L2, el);
                
                printf("A posicao do elemento %d na lista %d eh %d!\n", el, op2, posicao);

                break;
            case 12:
                printf("\nFazendo a diferenca simetrica entre lista 1 e lista 2\n");

                printf("Voce deseja que a lista criada tenha os elementos exclusivos de qual lista? ");
                op2 = digitaOpcao2();

                if (op2 == 1)
                    somenteEmL2(&L2, &L1, &L3);
                else
                    somenteEmL2(&L1, &L2, &L3);

                printf("Imprimindo lista resultante: \n");
                imprimeLista(&L3);
                break;

        }
    }
}
