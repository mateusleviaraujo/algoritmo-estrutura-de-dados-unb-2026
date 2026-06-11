#include <iostream>
#include <string>

using namespace std;

class Musica{
public:
    string nome;
    Musica* ant;
    Musica* prox;
    Musica(string nome){
        this->nome = nome;
        this->ant=nullptr;
        this->prox=nullptr;
    };
};

class Playlist{
public:
    Musica* primeiro;
    Musica* ultimo;

    Playlist () : primeiro(nullptr), ultimo(nullptr){};
    
    void adicionarMusica(string nome){
        Musica* novoNo = new Musica(nome);

        if(primeiro == nullptr){
            primeiro = novoNo;
            ultimo = novoNo;
        } else{
            ultimo->prox = novoNo;
            novoNo->ant = ultimo;
            ultimo = novoNo;
        }
        cout << "Musica: " << nome << " adicionada."<< endl;
    }
    
    void removerMusica(string nome){
        if (primeiro == nullptr){
            cout << "Sua playlist esta vazia." << endl;
            return;
        }
        Musica* atual = primeiro;

        while (atual != nullptr && atual->nome != nome){
            atual = atual->prox;
        }

        if(atual == nullptr){
            cout << "Musica nao encontrada.";
            return;
        }

        if(atual == primeiro){
            primeiro = atual->prox;
        } else{
            atual->ant->prox= atual->prox;
        }

        if(atual == ultimo){
            ultimo = atual->ant;
        } else{
            atual->prox->ant = atual->ant;
        }

        delete atual;
        cout << "Musica removida com sucesso" << endl;
    }

    void exibirPlaylist(){
        if (primeiro == nullptr){
            cout << "Playlist Vazia";
            return;
        }

        Musica* atual = primeiro;
        while(atual != nullptr){
            cout << atual->nome << endl;
            atual=atual->prox;
        }
    }
    
    void exibirInvertido(){
        if (ultimo == nullptr){
            cout << "Playlist Vazia";
            return;
        }

        Musica* atual = ultimo;
        while(atual != nullptr){
            cout << atual->nome << endl;
            atual=atual->ant;
        }
    }
};

int main(){
    Playlist minhaLista;

    minhaLista.adicionarMusica("Song 2 - Blur");
    minhaLista.adicionarMusica("Fluorescent Adolescent - Arctic Monkeys");
    minhaLista.adicionarMusica("Chop Suey! - System of a Down");

    minhaLista.exibirPlaylist();
    minhaLista.exibirInvertido();

    cout << "\nRemovendo o elemento do meio..." << endl;
    minhaLista.removerMusica("Fluorescent Adolescent - Arctic Monkeys");

    minhaLista.exibirPlaylist();

    cout << "\nEncerrando o programa..." << endl;
    return 0;
}