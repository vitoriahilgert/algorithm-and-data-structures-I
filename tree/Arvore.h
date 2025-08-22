struct Node
{
    int Info;
    Node *Esq;
    Node *Dir;
    Node *Pai;
};

typedef struct Node *NodePtr;

// Operadores primitivos

void Cria(NodePtr &R)
{
    R = nullptr;
}

bool Vazia(NodePtr &R)
{
    if (R == nullptr)
        return true;
    else
        return false;
}

void Insere(NodePtr &R, int X, bool &Ok)
{
    if (R == nullptr)
    {
        NodePtr RAux = new Node;
        RAux->Info = X;
        RAux->Esq = nullptr;
        RAux->Dir = nullptr;

        R = RAux;
        RAux = nullptr;

        Ok = true;
    }
    else if (X < R->Info)
        Insere(R->Esq, X, Ok);
    else if (X > R->Info)
        Insere(R->Dir, X, Ok);
    else
        Ok = false;
}

void Remove(NodePtr &R, int X, bool &Ok)
{
    NodePtr RAux;

    if (R == nullptr)
        Ok = false;
    else if (R->Info == X)
    {
        RAux = R;

        if (R->Esq == nullptr && R->Dir == nullptr)
        {
            delete RAux;
            R = nullptr;
        }
        else if (R->Esq != nullptr && R->Dir == nullptr)
        {
            R = R->Esq;
            delete RAux;
        }
        else if (R->Esq == nullptr && R->Dir != nullptr)
        {
            R = R->Dir;
            delete RAux;
        }
        else
        { // tem dois filhos
            RAux = R->Esq;
            while (RAux->Dir != nullptr)
                RAux = RAux->Dir;

            R->Info = RAux->Info;

            Remove(R->Esq, R->Info, Ok);
        }

        Ok = true;
    }
    else if (X < R->Info)
        Remove(R->Esq, X, Ok);
    else if (X > R->Info)
        Remove(R->Dir, X, Ok);
}

bool EstaNaArvore(NodePtr R, int X)
{
    if (R == nullptr)
        return false;
    else if (R->Info == X)
        return true;
    else if (X > R->Info)
        return EstaNaArvore(R->Dir, X);
    else if (X < R->Info)
        return EstaNaArvore(R->Esq, X);
}