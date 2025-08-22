#include "Arvore.h"
#include <iostream>
using namespace std;
#include <stdio.h>

// Protótipos de funções relacionadas à interface
void menu();
int digitaOpcao2();

int main()
{
    menu(); // Chama a função menu, que contém todo o necessário para o teste dos operadores primitivos e não primitivos
    return 0;
}

// Operadores não primitivos

bool IsABB(NodePtr R)
{
    if (R > R->Pai)
        return false;
    else if ((R->Esq != nullptr && R < R->Esq) ||
             R->Dir != nullptr && R < R->Dir)
        return false;
    else if (R->Esq >= R->Dir)
        return false;
    else
        return true && IsABB(R->Esq) && IsABB(R->Dir);
}

// Imprime o número de nós
int numeroNos(NodePtr R)
{
    if (R == nullptr)
        return 0;
    else
        return 1 + numeroNos(R->Esq) + numeroNos(R->Dir);
}

// Imprime todos os elementos em pré-ordem (raiz, esquerda, direita)
void ImprimeTodosPreOrdem(NodePtr R)
{
    if (R != nullptr)
    {
        cout << R->Info << endl;
        ImprimeTodosPreOrdem(R->Esq);
        ImprimeTodosPreOrdem(R->Dir);
    }
}

// Imprime todos os elementos em in-ordem crescente (esquerda, raiz, direita)
void ImprimeTodosInOrdemC(NodePtr R)
{
    if (R != nullptr)
    {
        ImprimeTodosInOrdemC(R->Esq);
        cout << R->Info << endl;
        ImprimeTodosInOrdemC(R->Dir);
    }
}

// Imprime todos os elementos em in-ordem decrescente (direita), raiz, esquerda)
void ImprimeTodosInOrdemD(NodePtr R)
{
    if (R != nullptr)
    {
        ImprimeTodosInOrdemD(R->Dir);
        cout << R->Info << endl;
        ImprimeTodosInOrdemD(R->Esq);
    }
}

// Retorna a soma todos os valores dos nós de uma árvore
int Soma(NodePtr R)
{
    if (R == nullptr)
        return 0;
    else
        return R->Info + Soma(R->Esq) + Soma(R->Dir);
}

// Retorna a quantia de nós que tem exatamente um filho
int NosComUmFilho(NodePtr R)
{
    if (R != nullptr)
    {
        // Casos em que o nó tem 0 ou 2 filhos
        if ((R->Esq == nullptr && R->Dir == nullptr) || (R->Esq != nullptr && R->Dir != nullptr))
            return 0 + NosComUmFilho(R->Esq) + NosComUmFilho(R->Dir);
        else
            return 1 + NosComUmFilho(R->Esq) + NosComUmFilho(R->Dir);
    }
    else
        return 0;
}

// Retorna se duas árvores são iguais (mesmos valores nos mesmos nós) ou não
bool SaoIguais(NodePtr R1, NodePtr R2)
{
    if (R1 == nullptr && R2 == nullptr)
        return true;
    else if ((R1 == nullptr && R2 != nullptr) || (R1 != nullptr && R2 == nullptr))
        return false;
    else
        return SaoIguais(R1->Esq, R2->Esq) && SaoIguais(R1->Dir, R2->Dir) && (R1->Info == R2->Info);
}

// Retorna o número de níveis de uma árvore
int Altura(NodePtr R)
{
    int alturaEsq, alturaDir;
    if (R == nullptr)
        return 0;
    // somar o total de elementos e fazer o log
    else
    {
        alturaEsq = 1 + Altura(R->Esq);
        alturaDir = 1 + Altura(R->Dir);

        if (alturaEsq > alturaDir)
            return alturaEsq;
        else
            return alturaDir;
    }
}

// Realiza a verificação de qual será a pilha utilizada pelos operadores do menu, com a restrição de opcao == 1 ou opcao == 2
// Retorna a opção
int digitaOpcao2()
{
    int op2 = -1;
    printf("\n");
    while (op2 != 1 && op2 != 2)
    {
        printf("Arvore que voce deseja utilizar (digite 1 para Arvore 1 e 2 para Arvore 2): ");
        scanf("%d", &op2);
    }
    return op2;
}

// Função para testar os operadores primitivos e não primitivos
void menu()
{
    // Declaração de variáveis locais
    int op = -1, op2, el, soma, numNos; // op é a variável de escolha de operador, op2 é a variável de escolha de pilha (1 ou 2)
    // el é para elemento da pilha e qtde para o operador não primitivo de mostrar quantidade de elementos de uma pilha
    bool deuCerto = false, isVazia, achou, saoIguais;

    // Criando as Arvores a serem utilizadas no menu
    NodePtr R1, R2;
    Cria(R1);
    Cria(R2);

    while (op != 1)
    {

        printf("\nOPERADORES:\n");
        printf("\n1 - FIM\n");
        printf("\n-> PRIMITIVOS:\n");
        printf("2 - Inserir\n");
        printf("3- Retirar\n");
        printf("4 - Verificar se esta vazia\n");
        printf("5 - Verificar se um elemento esta na Arvore\n");
        printf("\n-> NAO PRIMITIVOS:\n");
        printf("6 - Imprimir arvore em Pre-Ordem\n");
        printf("7 - Imprimir arvore em In-Ordem Crescente\n");
        printf("8 - Imprimir arvore em In-Ordem Decrescente\n");
        printf("9 - Somar todos os elementos de uma arvore\n");
        printf("10 - Retornar o numero de nos com exatamente um filho\n");
        printf("11 - Verificar se duas Arvores sao iguais\n");
        printf("12 - Retornar o número de nós de uma árvore\n");
        printf("\nDigite o numero equivalente a opcao desejada: ");
        scanf("%d", &op);

        switch (op)
        {
        case 2:
            op2 = digitaOpcao2();

            printf("Elemento que voce deseja inserir: ");
            cin >> el;

            printf("\nInserindo elemento %d\n", el);

            if (op2 == 1)
                Insere(R1, el, deuCerto);
            else
                Insere(R2, el, deuCerto);

            deuCerto ? printf("A insercao deu certo!\n") : printf("A insercao nao deu certo, elemento ja esta na arvore!\n");

            printf("\n");

            break;
        case 3:
            op2 = digitaOpcao2();

            printf("\nRemovendo elemento %d\n", op2);

            printf("Elemento que voce deseja remover: ");
            scanf("%d", &el);

            if (op2 == 1)
                Remove(R1, el, deuCerto);
            else
                Remove(R2, el, deuCerto);

            deuCerto ? printf("A remocao deu certo\n") : printf("A remocao nao deu certo, elemento nao encontrado na arvore!\n");

            break;
        case 4:
            op2 = digitaOpcao2();

            printf("\nVerificando se a Arvore %d esta vazia\n", op2);

            if (op2 == 1)
                isVazia = Vazia(R1);
            else
                isVazia = Vazia(R2);

            isVazia ? printf("A Arvore %d esta vazia!\n", op2) : printf("A Arvore %d nao esta vazia!\n", op2);

            break;
        case 5:
            op2 = digitaOpcao2();

            printf("\nVerificando se um elemento esta na Arvore %d\n", op2);

            printf("Elemento que voce deseja verificar: ");
            cin >> el;

            if (op2 == 1)
                achou = EstaNaArvore(R1, el);
            else
                achou = EstaNaArvore(R2, el);

            achou ? printf("O elemento %d esta na Arvore %d!\n", el, op2) : printf("O elemento %d nao esta na Arvore %d\n", el, op2);

            break;
        case 6:
            op2 = digitaOpcao2();

            printf("\nImprimindo Arvore em Pre-Ordem\n");

            if (op2 == 1)
                ImprimeTodosPreOrdem(R1);
            else
                ImprimeTodosPreOrdem(R2);

            printf("\n");

            break;
        case 7:
            op2 = digitaOpcao2();

            printf("\nImprimindo Arvore em In-Ordem Crescente\n");

            if (op2 == 1)
                ImprimeTodosInOrdemC(R1);
            else
                ImprimeTodosInOrdemC(R2);

            printf("\n");
            break;
        case 8:
            op2 = digitaOpcao2();

            printf("\nImprimindo Arvore em In-Ordem Decrescente\n");

            if (op2 == 1)
                ImprimeTodosInOrdemD(R1);
            else
                ImprimeTodosInOrdemD(R2);

            printf("\n");

            break;
        case 9:
            op2 = digitaOpcao2();

            printf("\nSomando todos os elementos de uma arvore\n");

            if (op2 == 1)
                soma = Soma(R1);
            else
                soma = Soma(R2);

            cout << "O valor da soma eh " << soma << endl;

            break;
        case 10:
            op2 = digitaOpcao2();

            printf("\nRetornando o numero de nos com exatamente um filho %d\n", op2);

            if (op2 == 1)
                numNos = NosComUmFilho(R1);
            else
                numNos = NosComUmFilho(R2);

            printf("A quantia de nos com um filho na Arvore %d eh %d!\n", op2, numNos);

            break;
        case 11:
            printf("\nVerificando se Arvore 1 e Arvore 2 sao iguais\n");

            saoIguais = SaoIguais(R1, R2);

            saoIguais ? cout << "Sao iguais!" : cout << "Nao sao iguais" << endl;

            break;
        case 12:
            op2 = digitaOpcao2();
            printf("\nSomando a quantia de nós\n");
            if (op2 == 1)
                numNos = numeroNos(R1);
            else
                numNos = numeroNos(R2);

            printf("A quantia de nos dessa Arvore %d eh %d!\n", op2, numNos);
        }
    }
}

/*
int main() {
    NodePtr R; // raiz da Árvore
    bool isVazia, deuCerto, achou;
    Cria(R);
    isVazia = Vazia(R);
    //cout << isVazia <<endl;
    Insere(R, 13, deuCerto);
    Insere(R, 9, deuCerto);
    Insere(R, 100, deuCerto);
    Insere(R, 53, deuCerto);
    Insere(R, 22, deuCerto);

    //ImprimeTodosPreOrdem(R);

    achou = EstaNaArvore(R, 100);
    cout << achou << endl;


    Remove(R, 100, deuCerto);

    //ImprimeTodosInOrdemC(R);

    achou = EstaNaArvore(R, 100);
    cout << achou << endl;
}
*/