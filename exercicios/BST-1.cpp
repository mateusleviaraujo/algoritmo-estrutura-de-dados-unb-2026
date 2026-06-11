#include <iostream>
#include <string>

using namespace std;

class Dicionario {
private:
    // Estrutura do Nó (Encapsulada)
    struct NoPalavra {
        string palavra;
        string significado;
        NoPalavra* esq;
        NoPalavra* dir;

        // Construtor do próprio nó
        NoPalavra(string pal, string sig) 
            : palavra(pal), significado(sig), esq(nullptr), dir(nullptr) {}
    };

    NoPalavra* raiz; // Atributo privado de controle da árvore

    // --- MÉTODOS AUXILIARES PRIVADOS (RECURSIVOS) ---

    // Auxiliar de Inserção
    NoPalavra* inserirAux(NoPalavra* noAtual, string palavra, string significado) {
        // Caso Base: Encontrou a posição vazia correta para criar o nó
        if (noAtual == nullptr) {
            return new NoPalavra(palavra, significado);
        }

        // Navega para a esquerda se a nova palavra for menor alfabeticamente
        if (palavra < noAtual->palavra) {
            noAtual->esq = inserirAux(noAtual->esq, palavra, significado);
        }
        // Navega para a direita se for maior
        else if (palavra > noAtual->palavra) {
            noAtual->dir = inserirAux(noAtual->dir, palavra, significado);
        }
        // Se a palavra já existir, apenas atualiza o significado
        else {
            noAtual->significado = significado;
        }

        return noAtual; // Retorna o ponteiro do nó atualizado
    }

    // Auxiliar de Busca
    string buscarAux(NoPalavra* noAtual, string palavra) {
        // Caso Base 1: Palavra não encontrada
        if (noAtual == nullptr) {
            return "Erro: Palavra nao encontrada no dicionario.";
        }

        // Caso Base 2: Palavra encontrada
        if (palavra == noAtual->palavra) {
            return noAtual->significado;
        }

        // Decisão do caminho recursivo
        if (palavra < noAtual->palavra) {
            return buscarAux(noAtual->esq, palavra);
        } else {
            return buscarAux(noAtual->dir, palavra);
        }
    }

    // Auxiliar do Caminhamento Em-Ordem (In-Order): Esquerda -> Raiz -> Direita
    void exibirEmOrdemAux(NoPalavra* noAtual) {
        if (noAtual != nullptr) {
            exibirEmOrdemAux(noAtual->esq); // Visita a subárvore esquerda
            
            // Visita a Raiz (Exibe os dados)
            cout << "Palavra: " << noAtual->palavra << endl;
            cout << "Significado: " << noAtual->significado << endl;
            cout << "-----------------------------------" << endl;
            
            exibirEmOrdemAux(noAtual->dir); // Visita a subárvore direita
        }
    }

    // Auxiliar do Destrutor (Pós-Ordem): Deleta os filhos antes de deletar o pai
    void destruirArvoreAux(NoPalavra* noAtual) {
        if (noAtual != nullptr) {
            destruirArvoreAux(noAtual->esq); // Limpa subárvore esquerda
            destruirArvoreAux(noAtual->dir); // Limpa subárvore direita
            delete noAtual;                  // Deleta o nó atual
        }
    }

public:
    // Construtor: Inicializa a árvore vazia com segurança
    Dicionario() : raiz(nullptr) {}

    // Destrutor: Aciona a limpeza recursiva a partir da raiz
    ~Dicionario() {
        destruirArvoreAux(raiz);
        cout << "\n[Destrutor] Memoria de todos os nos da arvore liberada com sucesso." << endl;
    }

    // --- INTERFACE PÚBLICA (MÉTODOS QUE O USUÁRIO DA CLASSE CHAMA) ---

    void inserir(string palavra, string significado) {
        raiz = inserirAux(raiz, palavra, significado);
    }

    string buscar(string palavra) {
        return buscarAux(raiz, palavra);
    }

    void exibirDicionario() {
        if (raiz == nullptr) {
            cout << "Dicionario vazio." << endl;
            return;
        }
        cout << "\n=== DICIONARIO EM ORDEM ALFABETICA ===" << endl;
        cout << "-----------------------------------" << endl;
        exibirEmOrdemAux(raiz);
    }
};

// Fluxo principal de testes
int main() {
    Dicionario meuDicio;

    // Inserindo chaves de forma desordenada para testar a propriedade da BST
    meuDicio.inserir("Pointer", "Variavel que armazena um endereco de memoria.");
    meuDicio.inserir("Class", "Molde para criacao de objetos em POO.");
    meuDicio.inserir("Recursion", "Funcao que chama a si mesma para resolver subproblemas.");
    meuDicio.inserir("Array", "Estrutura de dados homogenea e estatica.");

    // Exibindo a árvore. O percurso Em-Ordem DEVE mostrar os dados em ordem alfabética (A-Z)
    meuDicio.exibirDicionario();

    // Testando as buscas
    cout << "Buscando 'Recursion':\n-> " << meuDicio.buscar("Recursion") << endl;
    cout << "\nBuscando 'Encapsulation':\n-> " << meuDicio.buscar("Encapsulation") << endl;

    return 0;
}