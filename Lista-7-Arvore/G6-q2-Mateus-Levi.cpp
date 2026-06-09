#include <iostream>
#include <string>

using namespace std;

// Classe Aluno (Nó)
class Aluno {
public:
    int matricula; // Chave primária
    string nome;
    Aluno* esquerda;
    Aluno* direita;

    Aluno(int mat, string n)
    {
        this->matricula = mat;
        this->nome = n;
        this->esquerda = nullptr;
        this->direita = nullptr;
    }
};

// Classe ArvoreAcademica
class ArvoreAcademica {
private:
    Aluno* raiz;

    Aluno* inserirRecursivo(Aluno* no, int mat, string nome)
    {
        if (no == nullptr)
        {
            Aluno* novoAluno = new Aluno(mat, nome);
            return novoAluno;
        }

        if (mat < no->matricula)
        {
            no->esquerda = inserirRecursivo(no->esquerda, mat, nome);
        }
        else
        {
            if (mat > no->matricula)
            {
                no->direita = inserirRecursivo(no->direita, mat, nome);
            }
            else
            {
                cout << "Matricula " << mat << " ja cadastrada.\n";
            }
        }

        return no;
    }

    Aluno* buscarRecursivo(Aluno* no, int mat)
    {
        if (no == nullptr)
        {
            return nullptr;
        }

        if (no->matricula == mat)
        {
            return no;
        }

        if (mat < no->matricula)
        {
            Aluno* resultado = buscarRecursivo(no->esquerda, mat);
            return resultado;
        }
        else
        {
            Aluno* resultado = buscarRecursivo(no->direita, mat);
            return resultado;
        }
    }

    void inOrderRecursivo(Aluno* no)
    {
        if (no != nullptr)
        {
            inOrderRecursivo(no->esquerda);
            cout << "Matricula: " << no->matricula << " | Nome: " << no->nome << "\n";
            inOrderRecursivo(no->direita);
        }
    }

    void liberarMemoria(Aluno* no)
    {
        if (no != nullptr)
        {
            liberarMemoria(no->esquerda);
            liberarMemoria(no->direita);
            delete no;
        }
    }

public:
    ArvoreAcademica()
    {
        raiz = nullptr;
    }

    ~ArvoreAcademica()
    {
        liberarMemoria(raiz);
    }

    void cadastrar(int mat, string nome)
    {
        raiz = inserirRecursivo(raiz, mat, nome);
    }
    
    void pesquisar(int mat)
    {
        Aluno* res = buscarRecursivo(raiz, mat);

        if (res != nullptr)
        {
            cout << "Aluno Encontrado: " << res->nome << "\n";
        }
        else
        {
            cout << "Aluno com matricula " << mat << " nao encontrado.\n";
        }
    }

    void listar()
    {
        if (raiz == nullptr)
        {
            cout << "Nenhum aluno cadastrado.\n";
        }
        else
        {
            inOrderRecursivo(raiz);
        }
    }
};

int main()
{
    ArvoreAcademica academia;
    int opcao = 0;
    int matricula = 0;
    string nome;

    do
    {
        cout << "\n--- SISTEMA ACADEMICO ---\n";
        cout << "1. Cadastrar Aluno\n";
        cout << "2. Pesquisar Aluno\n";
        cout << "3. Listar Ordenado\n";
        cout << "4. Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao)
        {
            case 1:
            {
                cout << "Matricula (int): ";
                cin >> matricula;
                cin.ignore();

                cout << "Nome: ";
                getline(cin, nome);

                academia.cadastrar(matricula, nome);

                break;
            }

            case 2:
            {
                cout << "Digite a matricula para pesquisar: ";
                cin >> matricula;

                academia.pesquisar(matricula);

                break;
            }

            case 3:
            {
                cout << "\n--- ACERVO COMPLETO ORDENADO ---\n";
                academia.listar();

                break;
            }

            case 4:
            {
                cout << "Finalizando execucao.\n";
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