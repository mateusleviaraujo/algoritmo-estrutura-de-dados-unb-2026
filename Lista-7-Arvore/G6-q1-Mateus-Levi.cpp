#include <iostream>

using namespace std;

// Nó da árvore representando um produto
class Produto {
public:
    int id; // Chave
    int quantidade;
    Produto* esquerda;
    Produto* direita;

    Produto(int id, int quantidade)
    {
        this->id = id;
        this->quantidade = quantidade;
        this->esquerda = nullptr;
        this->direita = nullptr;
    }
};

// Gerenciador do Estoque via BST
class GerenciadorEstoque {
private:
    Produto* raiz;

    Produto* inserirRecursivo(Produto* no, int id, int qtd)
    {
        if (no == nullptr)
        {
            Produto* novoProduto = new Produto(id, qtd);
            return novoProduto;
        }

        if (id < no->id)
        {
            no->esquerda = inserirRecursivo(no->esquerda, id, qtd);
        }
        else if (id > no->id)
        {
            no->direita = inserirRecursivo(no->direita, id, qtd);
        }
        else
        {
            cout << "Produto com ID " << id << " ja existe. Atualizando quantidade.\n";
            no->quantidade = no->quantidade + qtd;
        }

        return no;
    }

    bool buscarRecursivo(Produto* no, int id)
    {
        if (no == nullptr)
        {
            return false;
        }

        if (no->id == id)
        {
            cout << "Produto Encontrado! ID: " << no->id << " | Qtd em Estoque: " << no->quantidade << "\n";
            return true;
        }

        if (id < no->id)
        {
            bool resultado = buscarRecursivo(no->esquerda, id);
            return resultado;
        }
        else
        {
            bool resultado = buscarRecursivo(no->direita, id);
            return resultado;
        }
    }

    void inOrderRecursivo(Produto* no)
    {
        if (no != nullptr)
        {
            inOrderRecursivo(no->esquerda);
            cout << "ID: " << no->id << " | Quantidade: " << no->quantidade << "\n";
            inOrderRecursivo(no->direita);
        }
    }

    void liberarMemoria(Produto* no)
    {
        if (no != nullptr)
        {
            liberarMemoria(no->esquerda);
            liberarMemoria(no->direita);
            delete no;
        }
    }

public:
    GerenciadorEstoque()
    {
        raiz = nullptr;
    }

    ~GerenciadorEstoque(){
        liberarMemoria(raiz);
    }

    void adicionarProduto(int id, int qtd){
        raiz = inserirRecursivo(raiz, id, qtd);
    }

    void buscarProduto(int id)
    {
        bool encontrado = buscarRecursivo(raiz, id);

        if (encontrado == false){
            cout << "Produto com ID " << id << " nao encontrado no estoque.\n";
        }
    }

    void relatorioGeral()
    {
        if (raiz == nullptr){
            cout << "Estoque vazio.\n";
        }
        else{
            inOrderRecursivo(raiz);
        }
    }
};

int main()
{
    GerenciadorEstoque estoque;
    int opcao = 0;
    int id = 0;
    int qtd = 0;

    do
    {
        cout << "\n--- GERENCIADOR DE ESTOQUE ---\n";
        cout << "1. Adicionar Produto\n";
        cout << "2. Buscar Produto\n";
        cout << "3. Relatorio Geral (In-order)\n";
        cout << "4. Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao)
        {
            case 1:
            {
                cout << "Digite o ID do produto: ";
                cin >> id;

                cout << "Digite a quantidade: ";
                cin >> qtd;

                estoque.adicionarProduto(id, qtd);

                break;
            }

            case 2:
            {
                cout << "Digite o ID para pesquisar: ";
                cin >> id;

                estoque.buscarProduto(id);

                break;
            }

            case 3:
            {
                cout << "\n--- PRODUTOS EM ORDEM CRESCENTE DE ID ---\n";
                estoque.relatorioGeral();

                break;
            }

            case 4:
            {
                cout << "Saindo...\n";
                break;
            }

            default:
            {
                cout << "Opcao invalida.\n";
                break;
            }
        }
    }
    while (opcao != 4);

    return 0;
}