#include <iostream>
#include <string>

using namespace std;

class Chamado {
public:
    int id;
    string descricao;
    Chamado* esquerda;
    Chamado* direita;

    Chamado(int id, string desc)
    {
        this->id = id;
        this->descricao = desc;
        this->esquerda = nullptr;
        this->direita = nullptr;
    }
};

class ArvoreChamados {
private:
    Chamado* raiz;

    Chamado* inserirRecursivo(Chamado* no, int id, string desc)
    {
        if (no == nullptr)
        {
            Chamado* novoChamado = new Chamado(id, desc);
            return novoChamado;
        }

        if (id < no->id)
        {
            no->esquerda = inserirRecursivo(no->esquerda, id, desc);
        }
        else
        {
            if (id > no->id)
            {
                no->direita = inserirRecursivo(no->direita, id, desc);
            }
        }

        return no;
    }

    Chamado* buscarRecursivo(Chamado* no, int id)
    {
        if (no == nullptr)
        {
            return nullptr;
        }

        if (no->id == id)
        {
            return no;
        }

        if (id < no->id)
        {
            Chamado* resultado = buscarRecursivo(no->esquerda, id);
            return resultado;
        }
        else
        {
            Chamado* resultado = buscarRecursivo(no->direita, id);
            return resultado;
        }
    }

    Chamado* encontrarMinimo(Chamado* no)
    {
        Chamado* atual = no;

        while (atual != nullptr && atual->esquerda != nullptr)
        {
            atual = atual->esquerda;
        }

        return atual;
    }

    Chamado* encontrarMaximo(Chamado* no)
    {
        Chamado* atual = no;

        while (atual != nullptr && atual->direita != nullptr)
        {
            atual = atual->direita;
        }

        return atual;
    }

    Chamado* removerRecursivo(Chamado* no, int id, bool& removido)
    {
        if (no == nullptr)
        {
            return no;
        }

        if (id < no->id)
        {
            no->esquerda = removerRecursivo(no->esquerda, id, removido);
        }
        else
        {
            if (id > no->id)
            {
                no->direita = removerRecursivo(no->direita, id, removido);
            }
            else
            {
                removido = true;

                if (no->esquerda == nullptr)
                {
                    Chamado* temp = no->direita;
                    delete no;
                    return temp;
                }
                else
                {
                    if (no->direita == nullptr)
                    {
                        Chamado* temp = no->esquerda;
                        delete no;
                        return temp;
                    }
                }

                Chamado* temp = encontrarMinimo(no->direita);
                no->id = temp->id;
                no->descricao = temp->descricao;
                no->direita = removerRecursivo(no->direita, temp->id, removido);
            }
        }

        return no;
    }

    void preOrdem(Chamado* no)
    {
        if (no != nullptr)
        {
            cout << "[" << no->id << "] " << no->descricao << "\n";
            preOrdem(no->esquerda);
            preOrdem(no->direita);
        }
    }

    void emOrdem(Chamado* no)
    {
        if (no != nullptr)
        {
            emOrdem(no->esquerda);
            cout << "[" << no->id << "] " << no->descricao << "\n";
            emOrdem(no->direita);
        }
    }

    void posOrdem(Chamado* no)
    {
        if (no != nullptr)
        {
            posOrdem(no->esquerda);
            posOrdem(no->direita);
            cout << "[" << no->id << "] " << no->descricao << "\n";
        }
    }

    int contarNos(Chamado* no)
    {
        if (no == nullptr)
        {
            return 0;
        }

        int esquerda = contarNos(no->esquerda);
        int direita = contarNos(no->direita);
        int total = 1 + esquerda + direita;
        return total;
    }

    void deletarArvore(Chamado* no)
    {
        if (no != nullptr)
        {
            deletarArvore(no->esquerda);
            deletarArvore(no->direita);
            delete no;
        }
    }

public:
    ArvoreChamados()
    {
        raiz = nullptr;
    }

    ~ArvoreChamados()
    {
        deletarArvore(raiz);
    }

    void inserir(int id, string desc)
    {
        raiz = inserirRecursivo(raiz, id, desc);
    }
    
    void buscar(int id)
    {
        Chamado* res = buscarRecursivo(raiz, id);

        if (res != nullptr)
        {
            cout << "Encontrado: " << res->descricao << "\n";
        }
        else
        {
            cout << "Chamado nao encontrado.\n";
        }
    }

    void remover(int id)
    {
        bool removido = false;
        raiz = removerRecursivo(raiz, id, removido);

        if (removido)
        {
            cout << "Chamado removido.\n";
        }
        else
        {
            cout << "Chamado nao encontrado.\n";
        }
    }

    void exibirPre()
    {
        preOrdem(raiz);
    }

    void exibirEm()
    {
        emOrdem(raiz);
    }

    void exibirPos()
    {
        posOrdem(raiz);
    }

    void mostrarExtremos()
    {
        if (raiz == nullptr)
        {
            cout << "Arvore vazia.\n";
            return;
        }

        Chamado* menor = encontrarMinimo(raiz);
        Chamado* maior = encontrarMaximo(raiz);

        if (menor != nullptr)
        {
            cout << "Menor: " << menor->id << "\n";
        }

        if (maior != nullptr)
        {
            cout << "Maior: " << maior->id << "\n";
        }
    }

    void mostrarTotal()
    {
        int totalNos = contarNos(raiz);
        cout << "Total de nos: " << totalNos << "\n";
    }
};

int main()
{
    ArvoreChamados ac;
    int opcao = 0;
    int id = 0;
    string desc;

    do
    {
        cout << "\n--- MENU CHAMADOS ---\n";
        cout << "1-Inserir\n";
        cout << "2-Buscar\n";
        cout << "3-Remover\n";
        cout << "4-Pre-ordem\n";
        cout << "5-Em-ordem\n";
        cout << "6-Pos-ordem\n";
        cout << "7-Menor/Maior\n";
        cout << "8-Total nos\n";
        cout << "9-Encerrar\n";
        cout << "Opcao: ";
        cin >> opcao;

        switch (opcao)
        {
            case 1:
            {
                cout << "ID: ";
                cin >> id;
                cin.ignore();

                cout << "Desc: ";
                getline(cin, desc);

                ac.inserir(id, desc);

                break;
            }

            case 2:
            {
                cout << "Buscar ID: ";
                cin >> id;

                ac.buscar(id);

                break;
            }

            case 3:
            {
                cout << "Remover ID: ";
                cin >> id;

                ac.remover(id);

                break;
            }

            case 4:
            {
                ac.exibirPre();
                break;
            }

            case 5:
            {
                ac.exibirEm();
                break;
            }

            case 6:
            {
                ac.exibirPos();
                break;
            }

            case 7:
            {
                ac.mostrarExtremos();
                break;
            }

            case 8:
            {
                ac.mostrarTotal();
                break;
            }

            case 9:
            {
                break;
            }

            default:
            {
                cout << "Opcao invalida.\n";
                break;
            }
        }
    }
    while (opcao != 9);

    return 0;
}