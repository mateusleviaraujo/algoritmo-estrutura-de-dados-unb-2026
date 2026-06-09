#include <iostream>
#include <string>
#include <vector>

using namespace std;

class NoNario {
public:
    string nome;
    bool isCategoria; // true se for categoria, false se for equipe
    vector<NoNario*> filhos;

    NoNario(string nome, bool isCategoria)
    {
        this->nome = nome;
        this->isCategoria = isCategoria;
    }

    ~NoNario()
    {
        for (int i = 0; i < static_cast<int>(filhos.size()); i++)
        {
            NoNario* filho = filhos[i];
            delete filho;
        }
    }
};

class ArvoreTorneio {
private:
    NoNario* raiz;

    NoNario* buscarCat(NoNario* atual, string nome)
    {
        if (atual == nullptr)
        {
            return nullptr;
        }

        if (atual->isCategoria == true && atual->nome == nome)
        {
            return atual;
        }

        for (int i = 0; i < static_cast<int>(atual->filhos.size()); i++)
        {
            NoNario* filho = atual->filhos[i];
            NoNario* resultado = buscarCat(filho, nome);

            if (resultado != nullptr)
            {
                return resultado;
            }
        }

        return nullptr;
    }

    NoNario* buscarGeral(NoNario* atual, string nome)
    {
        if (atual == nullptr)
        {
            return nullptr;
        }

        if (atual->nome == nome)
        {
            return atual;
        }

        for (int i = 0; i < static_cast<int>(atual->filhos.size()); i++)
        {
            NoNario* filho = atual->filhos[i];
            NoNario* resultado = buscarGeral(filho, nome);

            if (resultado != nullptr)
            {
                return resultado;
            }
        }

        return nullptr;
    }

    void printArvore(NoNario* no, int nivel)
    {
        if (no == nullptr)
        {
            return;
        }

        for (int i = 0; i < nivel; i++)
        {
            cout << "  ";
        }

        cout << "- " << no->nome;

        if (no == raiz)
        {
            cout << " (Federacao)";
        }
        else
        {
            if (no->isCategoria == true)
            {
                cout << " [Cat]";
            }
            else
            {
                cout << " [Equipe]";
            }
        }

        cout << "\n";

        for (int i = 0; i < static_cast<int>(no->filhos.size()); i++)
        {
            NoNario* filho = no->filhos[i];
            printArvore(filho, nivel + 1);
        }
    }

public:
    ArvoreTorneio(string nomeFederacao)
    {
        raiz = new NoNario(nomeFederacao, true);
    }

    ~ArvoreTorneio()
    {
        delete raiz;
    }

    void cadastrarCategoria(string nome)
    {
        NoNario* categoria = new NoNario(nome, true);
        raiz->filhos.push_back(categoria);
        cout << "Categoria adicionada.\n";
    }

    void cadastrarEquipe(string categoriaNome, string equipeNome)
    {
        NoNario* categoriaEncontrada = buscarCat(raiz, categoriaNome);

        if (categoriaEncontrada != nullptr)
        {
            NoNario* equipe = new NoNario(equipeNome, false);
            categoriaEncontrada->filhos.push_back(equipe);
            cout << "Equipe adicionada.\n";
        }
        else
        {
            cout << "Categoria nao encontrada.\n";
        }
    }

    void buscar(string nome)
    {
        NoNario* resultado = buscarGeral(raiz, nome);

        if (resultado != nullptr)
        {
            if (resultado->isCategoria == true)
            {
                cout << "Encontrado: " << resultado->nome << " (Categoria/Fed)\n";
            }
            else
            {
                cout << "Encontrado: " << resultado->nome << " (Equipe)\n";
            }
        }
        else
        {
            cout << "Nao encontrado.\n";
        }
    }

    void listarCategorias()
    {
        for (int i = 0; i < static_cast<int>(raiz->filhos.size()); i++)
        {
            NoNario* filho = raiz->filhos[i];

            if (filho->isCategoria == true)
            {
                cout << "Cat: " << filho->nome << "\n";
            }
        }
    }

    void listarEquipes(string categoriaNome)
    {
        NoNario* categoriaEncontrada = buscarCat(raiz, categoriaNome);

        if (categoriaEncontrada != nullptr)
        {
            for (int i = 0; i < static_cast<int>(categoriaEncontrada->filhos.size()); i++)
            {
                NoNario* filho = categoriaEncontrada->filhos[i];
                cout << "Equipe: " << filho->nome << "\n";
            }
        }
        else
        {
            cout << "Categoria nao encontrada.\n";
        }
    }

    void quantEquipes(string categoriaNome)
    {
        NoNario* categoriaEncontrada = buscarCat(raiz, categoriaNome);

        if (categoriaEncontrada != nullptr)
        {
            int quantidade = static_cast<int>(categoriaEncontrada->filhos.size());
            cout << "Quantidade: " << quantidade << "\n";
        }
        else
        {
            cout << "Categoria nao encontrada.\n";
        }
    }

    void exibirHierarquia()
    {
        printArvore(raiz, 0);
    }

    void removerEquipe(string nomeEquipe)
    {
        for (int i = 0; i < static_cast<int>(raiz->filhos.size()); i++)
        {
            NoNario* categoria = raiz->filhos[i];

            for (int j = 0; j < static_cast<int>(categoria->filhos.size()); j++)
            {
                NoNario* equipe = categoria->filhos[j];

                if (equipe->nome == nomeEquipe)
                {
                    delete equipe;
                    categoria->filhos.erase(categoria->filhos.begin() + j);
                    cout << "Equipe removida.\n";
                    return;
                }
            }
        }

        cout << "Equipe nao encontrada.\n";
    }
};

int main()
{
    ArvoreTorneio torneio("Federacao Central");
    int opcao = 0;
    string s1;
    string s2;

    do
    {
        cout << "\n--- MENU TORNEIO ---\n";
        cout << "1-Cadastrar Categoria\n";
        cout << "2-Cadastrar Equipe\n";
        cout << "3-Buscar\n";
        cout << "4-Listar Categorias\n";
        cout << "5-Listar Equipes de Categoria\n";
        cout << "6-Quantidade de Equipes\n";
        cout << "7-Hierarquia\n";
        cout << "8-Remover Equipe\n";
        cout << "9-Sair\n";
        cout << "Opcao: ";
        cin >> opcao;
        cin.ignore();

        if (opcao == 1)
        {
            cout << "Nome da Categoria: ";
            getline(cin, s1);
            torneio.cadastrarCategoria(s1);
        }
        else
        {
            if (opcao == 2)
            {
                cout << "Categoria: ";
                getline(cin, s1);
                cout << "Equipe: ";
                getline(cin, s2);
                torneio.cadastrarEquipe(s1, s2);
            }
            else
            {
                if (opcao == 3)
                {
                    cout << "Buscar: ";
                    getline(cin, s1);
                    torneio.buscar(s1);
                }
                else
                {
                    if (opcao == 4)
                    {
                        torneio.listarCategorias();
                    }
                    else
                    {
                        if (opcao == 5)
                        {
                            cout << "Categoria: ";
                            getline(cin, s1);
                            torneio.listarEquipes(s1);
                        }
                        else
                        {
                            if (opcao == 6)
                            {
                                cout << "Categoria: ";
                                getline(cin, s1);
                                torneio.quantEquipes(s1);
                            }
                            else
                            {
                                if (opcao == 7)
                                {
                                    torneio.exibirHierarquia();
                                }
                                else
                                {
                                    if (opcao == 8)
                                    {
                                        cout << "Equipe: ";
                                        getline(cin, s1);
                                        torneio.removerEquipe(s1);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    while (opcao != 9);

    return 0;
}