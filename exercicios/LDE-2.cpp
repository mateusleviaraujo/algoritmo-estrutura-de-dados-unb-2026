#include <iostream>
#include <string>

using namespace std;

class Node{
public:
    string conteudo;
    Node* ant;
    Node* prox;
    Node(string conteudo) : conteudo(conteudo), ant(nullptr), prox(nullptr){}
};

class ListaSimples{
public:
    Node* primeiro;
    Node* ultimo;

    void inserirInicio(string valor){
        Node* novoNo = new Node(valor);
        if(primeiro == nullptr){
            primeiro = novoNo;
            return;
        }
        novoNo->prox = primeiro;
        primeiro->ant = novoNo;
        primeiro = novoNo;
    }

    void removerInicio(){
        if(primeiro == nullptr){
            cout << "Lista Vazia!" << endl;
            return;
        }
        Node* temp = primeiro;

        if(primeiro == ultimo){
            primeiro = nullptr;
            ultimo = nullptr;
        } else {
            primeiro = primeiro->prox;
            primeiro->ant = nullptr;
        }
        delete temp;
    }

    void exibir(){
        Node* atual = primeiro;
        while(atual != nullptr){
            cout << atual->conteudo << endl;
            atual = atual->prox;
        }
    }
};

int main(){
    ListaSimples minhaLista;
    minhaLista.inserirInicio("opa");
    minhaLista.inserirInicio("como");
    minhaLista.inserirInicio("vai");
    minhaLista.inserirInicio("vc?");
    minhaLista.exibir();
    return 0;
}
