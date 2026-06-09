#include <iostream>
#include <string>
#include <limits>

using namespace std;

// Classe que representa uma Música (Nó da Lista)
class Musica {
public:
    string titulo;
    string artista;
    Musica* anterior;
    Musica* proximo;

    Musica(string t, string a)
    {
        this->titulo = t;
        this->artista = a;
        this->anterior = nullptr;
        this->proximo = nullptr;
    }
};

// Classe que gerencia a Playlist (Lista Duplamente Encadeada)
class Playlist {
private:
    Musica* cabeca;
    Musica* cauda;
    Musica* musicaAtual;

public:
    Playlist()
    {
        this->cabeca = nullptr;
        this->cauda = nullptr;
        this->musicaAtual = nullptr;
    }

    // Adiciona música ao final da playlist
    void adicionarMusica(string titulo, string artista)
    {
        Musica* nova = new Musica(titulo, artista);

        if (this->cabeca == nullptr)
        {
            this->cabeca = nova;
            this->cauda = nova;
            this->musicaAtual = nova;
        }
        else
        {
            this->cauda->proximo = nova;
            nova->anterior = this->cauda;
            this->cauda = nova;
        }

        cout << "Musica \"" << titulo << "\" adicionada com sucesso!" << endl;
    }

    void proximaMusica()
    {
        if (this->musicaAtual != nullptr && this->musicaAtual->proximo != nullptr)
        {
            this->musicaAtual = this->musicaAtual->proximo;
            cout << "Avancando..." << endl;
        }
        else
        {
            cout << "Voce ja esta na ultima musica da playlist." << endl;
        }
    }

    void musicaAnterior()
    {
        if (this->musicaAtual != nullptr && this->musicaAtual->anterior != nullptr)
        {
            this->musicaAtual = this->musicaAtual->anterior;
            cout << "Voltando..." << endl;
        }
        else
        {
            cout << "Voce ja esta na primeira musica da playlist." << endl;
        }
    }

    void exibirAtual()
    {
        if (this->musicaAtual != nullptr)
        {
            cout << endl;
            cout << "=======================================" << endl;
            cout << "Tocando Agora: " << this->musicaAtual->titulo << endl;
            cout << "Artista: " << this->musicaAtual->artista << endl;
            cout << "=======================================" << endl;
            cout << endl;
        }
        else
        {
            cout << endl;
            cout << "A playlist esta vazia." << endl;
            cout << endl;
        }
    }

    // Destrutor para limpar a memória
    ~Playlist()
    {
        Musica* temp = this->cabeca;

        while (temp != nullptr)
        {
            Musica* prox = temp->proximo;
            delete temp;
            temp = prox;
        }
    }
};

// Função para exibir o menu e tratar a interface
void exibirMenu()
{
    Playlist minhaPlaylist;
    int opcao = 0;

    while (opcao != 5)
    {
        cout << "--- MINI SPOTIFY (C++) ---" << endl;
        cout << "1. Adicionar Musica" << endl;
        cout << "2. Proxima Musica" << endl;
        cout << "3. Musica Anterior" << endl;
        cout << "4. Ver Musica Atual" << endl;
        cout << "5. Sair" << endl;
        cout << "Escolha uma opcao: ";

        if (!(cin >> opcao))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        string t;
        string a;

        switch (opcao)
        {
            case 1:
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Titulo da musica: ";
                getline(cin, t);
                cout << "Artista: ";
                getline(cin, a);
                minhaPlaylist.adicionarMusica(t, a);
                break;
            }

            case 2:
            {
                minhaPlaylist.proximaMusica();
                minhaPlaylist.exibirAtual();
                break;
            }

            case 3:
            {
                minhaPlaylist.musicaAnterior();
                minhaPlaylist.exibirAtual();
                break;
            }

            case 4:
            {
                minhaPlaylist.exibirAtual();
                break;
            }

            case 5:
            {
                cout << "Saindo do Player..." << endl;
                break;
            }

            default:
            {
                cout << "Opcao invalida!" << endl;
                break;
            }
        }
    }
}

int main()
{
    exibirMenu();
    return 0;
}