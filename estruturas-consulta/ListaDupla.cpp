#include <iostream>
#include <string>

using namespace std;

class ListaDupla {
private:
    struct Node {
        int dado; // Mude para o tipo solicitado (string, objeto, etc.)
        Node* ant;
        Node* prox;
        Node(int valor) : dado(valor), ant(nullptr), prox(nullptr) {}
    };

    Node* primeiro;
    Node* ultimo;

public:
    // Construtor Padrão
    ListaDupla() : primeiro(nullptr), ultimo(nullptr) {}

    // Destrutor OBRIGATÓRIO (Zera a memória Heap)
    ~ListaDupla() {
        Node* atual = primeiro;
        while (atual != nullptr) {
            Node* proximo = atual->prox;
            delete atual;
            atual = proximo;
        }
    }

    // Inserção no Início
    void inserirInicio(int valor) {
        Node* novo = new Node(valor);
        if (primeiro == nullptr) { primeiro = ultimo = novo; return; }
        novo->prox = primeiro;
        primeiro->ant = novo;
        primeiro = novo;
    }

    // Inserção no Fim
    void inserirFim(int valor) {
        Node* novo = new Node(valor);
        if (primeiro == nullptr) { primeiro = ultimo = novo; return; }
        ultimo->prox = novo;
        novo->ant = ultimo;
        ultimo = novo;
    }

    // Remoção do Início
    void removerInicio() {
        if (primeiro == nullptr) return;
        Node* temp = primeiro;
        if (primeiro == ultimo) { primeiro = ultimo = nullptr; }
        else { primeiro = primeiro->prox; primeiro->ant = nullptr; }
        delete temp;
    }

    // Percurso Direto (Exibição)
    void exibir() {
        Node* atual = primeiro;
        while (atual != nullptr) {
            // Lógica de exibição aqui (ex: cout << atual->dado)
            atual = atual->prox;
        }
    }
};