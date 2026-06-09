#include <iostream>
#include <string>
#include <fstream>

using namespace std;

// Classe que representa cada estado (nó) na lista duplamente encadeada
class Node {
public:
    string conteudo;
    Node* anterior;
    Node* proximo;

    Node(string texto)
    {
        this->conteudo = texto;
        this->anterior = nullptr;
        this->proximo = nullptr;
    }
};

// Gerenciador do Histórico (Lista Duplamente Encadeada)
class HistoricoEditor {
private:
    Node* atual;
    Node* inicio;

    // Limpa os nós à frente quando uma nova alteração é feita no meio do histórico
    void deletarFuturo(Node* no)
    {
        while (no != nullptr)
        {
            Node* proximo = no->proximo;
            delete no;
            no = proximo;
        }
    }

public:
    HistoricoEditor(string textoInicial)
    {
        this->inicio = new Node(textoInicial);
        this->atual = this->inicio;
    }

    // Adiciona um novo estado e descarta o que poderia ser refeito
    void novaAlteracao(string novoTexto)
    {
        if (this->atual->proximo != nullptr)
        {
            this->deletarFuturo(this->atual->proximo);
            this->atual->proximo = nullptr;
        }

        Node* novoNo = new Node(novoTexto);
        novoNo->anterior = this->atual;
        this->atual->proximo = novoNo;
        this->atual = novoNo;

        cout << "Nova alteracao salva." << endl;
    }

    void desfazer()
    {
        if (this->atual->anterior != nullptr)
        {
            this->atual = this->atual->anterior;
            cout << "Desfeito: " << this->atual->conteudo << endl;
        }
        else
        {
            cout << "Nada para desfazer." << endl;
        }
    }

    void refazer()
    {
        if (this->atual->proximo != nullptr)
        {
            this->atual = this->atual->proximo;
            cout << "Refeito: " << this->atual->conteudo << endl;
        }
        else
        {
            cout << "Nada para refazer." << endl;
        }
    }

    void salvarEmArquivo(string nomeArquivo)
    {
        ofstream arquivo(nomeArquivo);

        if (arquivo.is_open() == true)
        {
            arquivo << this->atual->conteudo;
            arquivo.close();
            cout << "Estado atual salvo em '" << nomeArquivo << "' com sucesso." << endl;
        }
        else
        {
            cerr << "Erro ao abrir o arquivo!" << endl;
        }
    }

    void exibirEstado()
    {
        cout << "\n--- Estado Atual ---\n";
        cout << this->atual->conteudo << "\n";
        cout << "--------------------\n";
        cout << endl;
    }
};

int main()
{
    HistoricoEditor editor("Texto Inicial");

    editor.novaAlteracao("Texto com a primeira frase.");
    editor.novaAlteracao("Texto com a primeira e segunda frase.");

    editor.desfazer(); // Volta para "Texto com a primeira frase."

    // Nova alteração aqui deve apagar o futuro ("segunda frase")
    editor.novaAlteracao("Texto com uma nova ramificacao.");

    editor.refazer(); // Deve dizer que não há nada para refazer

    editor.exibirEstado();
    editor.salvarEmArquivo("snapshot.txt");

    return 0;
}