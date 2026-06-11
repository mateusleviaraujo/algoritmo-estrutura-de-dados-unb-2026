#include <iostream>

using namespace std;

class ArvoreMinima {
private:
    // Transformado de 'struct' para 'class'
    class No {
    public: // OBRIGATÓRIO: Permite que a classe ArvoreMinima acesse os atributos do nó
        int chave;
        No* esq;
        No* dir;

        // Construtor da classe interna
        No(int valor) : chave(valor), esq(nullptr), dir(nullptr) {}
    };

    No* raiz; // Ponteiro para a raiz da árvore

    // --- Métodos Privados Auxiliares (Recursivos) ---

    No* inserirAux(No* noAtual, int valor) {
        if (noAtual == nullptr) {
            return new No(valor); // Instanciação da classe No
        }
        if (valor < noAtual->chave) {
            noAtual->esq = inserirAux(noAtual->esq, valor);
        } else if (valor > noAtual->chave) {
            noAtual->dir = inserirAux(noAtual->dir, valor);
        }
        return noAtual;
    }

    int contarNosAux(No* noAtual) {
        if (noAtual == nullptr) {
            return 0;
        }
        return 1 + contarNosAux(noAtual->esq) + contarNosAux(noAtual->dir);
    }

    bool existeAux(No* noAtual, int valor) {
        if (noAtual == nullptr) {
            return false;
        }
        if (noAtual->chave == valor) {
            return true;
        }
        
        if (valor < noAtual->chave) {
            return existeAux(noAtual->esq, valor);
        } else {
            return existeAux(noAtual->dir, valor);
        }
    }

    void destruirAux(No* noAtual) {
        if (noAtual != nullptr) {
            destruirAux(noAtual->esq);
            destruirAux(noAtual->dir);
            delete noAtual; // Desaloca o objeto da classe No
        }
    }

public:
    ArvoreMinima() : raiz(nullptr) {}

    ~ArvoreMinima() {
        destruirAux(raiz);
    }

    // --- Interface Pública ---

    void inserir(int valor) {
        raiz = inserirAux(raiz, valor);
    }

    int contarNos() {
        return contarNosAux(raiz);
    }

    bool existe(int valor) {
        return existeAux(raiz, valor);
    }
};

int main() {
    ArvoreMinima arvore;

    arvore.inserir(50);
    arvore.inserir(30);
    arvore.inserir(70);
    arvore.inserir(20);
    arvore.inserir(40);

    cout << "Total de nos na arvore: " << arvore.contarNos() << " (Esperado: 5)" << endl;

    cout << "\nVerificando se o numero 40 existe: ";
    if (arvore.existe(40)) cout << "Sim, existe!" << endl;
    else cout << "Nao encontrado." << endl;

    return 0;
}