#include <stdbool.h>
#define TAM 10

struct
{
    int topo;
    char elementos[TAM];
} typedef Pilha;

// recebe um valor X e insere no topo da pilha
void Empilha(Pilha *P, char X, bool *DeuCerto);

// retirar o valor do topo da pilha

// o valor X não é algo que estou informando para a função
// pelo contrário, é um valor que a função está informando para mim
// no retorno dela
// o valor X é o valor que foi desempilhado, o valor que estava no topo
void Desempilha(Pilha *P, char *X, bool *DeuCerto);

// Inicializar as variáveis da pilha que foi passada.
// Por exemplo, definindo o topo como -1 (pq ainda nao tem nenhum elemento) e fazendo o vetor 'elementos' apontar para nulo
void Cria(Pilha *P);

// Verifica se a pilha está vazia ou não, retornando true se estiver vazia
// Quando a pilha está vazia, o topo é igual a -1
bool Vazia(Pilha *P);

// Verifica se a pilha está cheia ou não, retornando true se estiver cheia
// Quando a pilha está cheia, o topo é igual a TAM - 1
// Por exemplo, 9 se o TAM = 10
bool Cheia(Pilha *P);

// Implementação das operações primitivas
void Cria(Pilha *p)
{
    p->topo = -1;
}

bool Vazia(Pilha *p)
{
    if (p->topo == -1)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Cheia(Pilha *p)
{
    if (p->topo == (TAM - 1))
    {
        return true;
    }
    else
    {
        return false;
    }
}

// O Empilha faz a operação para apenas um elemento, que é o X
void Empilha(Pilha *P, char X, bool *DeuCerto)
{
    if (Cheia(P))
    {
        *DeuCerto = false;
    }
    else
    {
        P->topo++;
        P->elementos[P->topo] = X;
        *DeuCerto = true;
    }
    // Verificar se dá p/ inserir, ou seja, se não está cheia
    // Se dá para inserir:
    // topo recebe topo + 1
    // elementos[topo] recebe o valor X
}

void Desempilha(Pilha *P, char *X, bool *DeuCerto)
{
    if (Vazia(P))
    {
        *DeuCerto = false;
    }
    else
    {
        // X recebe o valor que está no topo do meu vetor de elementos
        // dentro da pilha, estou pegando o vetor de elementos
        // e a posição desse vetor é o topo da pilha
        *X = P->elementos[P->topo];
        P->topo--;
    }
    // Verificar se dá p/ desempilhar, ou seja, se não está vazia
    // Se dá para desempilhar:
    // atribuir a X o valor que foi desempilhado
    // topo recebe topo - 1
}

// Roteiro de estudos:
// Reimplementar as operações primitivas,
// pode consultar esse arquivo mas tenta fazer "do zero"
// Exercícios 2.2, 2,3 e 2,4
// Se der tempo, os exercícios de fixação (mas não é prioridade)