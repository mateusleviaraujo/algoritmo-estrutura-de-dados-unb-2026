#include <iostream>
#include <string>
using namespace std;

class ArvoreBST {
private:
    struct No {
        int chave;
        No* esq;
        No* dir;
        No(int valor) : chave(valor), esq(nullptr), dir(nullptr) {}
    };

    No* raiz;

    // --- Métodos Auxiliares Privados (Recursivos) ---
    
    No* inserirRecursivo(No* atual, int valor) {
        if (atual == nullptr) return new No(valor);
        if (valor < atual->chave)  atual->esq = inserirRecursivo(atual->esq, valor);
        else if (valor > atual->chave) atual->dir = inserirRecursivo(atual->dir, valor);
        return atual;
    }

    bool buscarRecursivo(No* atual, int valor) {
        if (atual == nullptr) return false;
        if (atual->chave == valor) return true;
        if (valor < atual->chave) return buscarRecursivo(atual->esq, valor);
        return buscarRecursivo(atual->dir, valor);
    }

    void emOrdemRecursivo(No* atual) {
        if (atual == nullptr) return;
        emOrdemRecursivo(atual->esq);
        // Processa o nó aqui (Exibe ordenado se for BST)
        emOrdemRecursivo(atual->dir);
    }

    void destruirRecursivo(No* atual) {
        if (atual == nullptr) return;
        destruirRecursivo(atual->esq);
        destruirRecursivo(atual->dir);
        delete atual; // Pós-ordem para não perder os filhos
    }

public:
    ArvoreBST() : raiz(nullptr) {}
    
    ~ArvoreBST() {
        destruirRecursivo(raiz);
    }

    // --- Interface Pública ---
    void inserir(int valor) { raiz = inserirRecursivo(raiz, valor); }
    bool buscar(int valor)  { return buscarRecursivo(raiz, valor); }
    void exibirEmOrdem()    { emOrdemRecursivo(raiz); }
};