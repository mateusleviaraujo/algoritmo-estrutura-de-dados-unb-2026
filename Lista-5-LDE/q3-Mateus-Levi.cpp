#include <iostream>
#include <string>

using namespace std;

// Representa uma Ambulância no sistema
class Ambulancia {
public:
    string id;
    Ambulancia* proximo;

    Ambulancia(string nome)
    {
        this->id = nome;
        this->proximo = nullptr;
    }
};

// Gerenciador da Fila do Hospital
class SistemaDespacho {
private:
    Ambulancia* frente;
    Ambulancia* fim;

public:
    SistemaDespacho()
    {
        this->frente = nullptr;
        this->fim = nullptr;
    }

    // Ambulância comum entra no final da fila
    void entradaPadrao(string id)
    {
        Ambulancia* nova = new Ambulancia(id);

        if (this->fim == nullptr)
        {
            this->frente = nova;
            this->fim = nova;
        }
        else
        {
            this->fim->proximo = nova;
            this->fim = nova;
        }

        cout << "[PADRAO] Ambulancia " << id << " entrou na fila de espera." << endl;
    }

    // Paciente crítico: Ambulância vai para o início da fila
    void chamadoEmergencia(string id)
    {
        Ambulancia* nova = new Ambulancia(id);

        if (this->frente == nullptr)
        {
            this->frente = nova;
            this->fim = nova;
        }
        else
        {
            nova->proximo = this->frente;
            this->frente = nova;
        }

        cout << "[EMERGENCIA] Ambulancia " << id << " FUROU A FILA para desembarque imediato!" << endl;
    }

    // Libera a baia atendendo quem está na frente da fila
    void liberarBaia()
    {
        if (this->frente == nullptr)
        {
            cout << "Baia livre, mas nao ha ambulancias na fila." << endl;
            return;
        }

        Ambulancia* temp = this->frente;

        cout << ">>> Atendendo agora: Ambulancia " << temp->id << " na baia de desembarque." << endl;

        this->frente = this->frente->proximo;

        if (this->frente == nullptr)
        {
            this->fim = nullptr;
        }

        delete temp;
    }

    void exibirFila()
    {
        if (this->frente == nullptr)
        {
            cout << "Fila vazia." << endl;
            return;
        }

        Ambulancia* atual = this->frente;

        cout << "Fila atual: ";

        while (atual != nullptr)
        {
            cout << "[" << atual->id << "] -> ";
            atual = atual->proximo;
        }

        cout << "FIM" << endl;
    }
};

int main()
{
    SistemaDespacho hospital;

    hospital.entradaPadrao("Ambulancia-01");
    hospital.entradaPadrao("Ambulancia-02");
    hospital.entradaPadrao("Ambulancia-03");

    hospital.exibirFila();

    // Chega um caso crítico
    hospital.chamadoEmergencia("UTI-MOVEL-99");

    hospital.exibirFila();

    // Processando os atendimentos
    hospital.liberarBaia(); // Atende a UTI-MOVEL-99 primeiro
    hospital.liberarBaia(); // Atende a Ambulancia-01

    return 0;
}