#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Produto
{
    string nome;
    float preco;
};

int main()
{
    vector<Produto> estoque;
    int opcao = 0;

    do
    {
        cout << "\n--- SISTEMA DA LOJA ---\n";
        cout << "1: Cadastrar produtos\n";
        cout << "2: Ordenar Preco (Selection)\n";
        cout << "3: Ordenar Nome (Insertion)\n";
        cout << "4: Exibir\n";
        cout << "0: Sair\n";
        cout << "Opcao: ";
        cin >> opcao;

        switch (opcao)
        {
            case 1:
            {
                int n = 0;
                cout << "Quantos produtos? ";
                cin >> n;

                for (int i = 0; i < n; i++)
                {
                    Produto p;
                    cout << "Nome: ";
                    cin.ignore();
                    getline(cin, p.nome);

                    cout << "Preco: ";
                    cin >> p.preco;
                    estoque.push_back(p);
                }
                break;
            }

            case 2:
            {
                int tamanho = static_cast<int>(estoque.size());
                for (int i = 0; i < tamanho - 1; i++)
                {
                    int m = i;
                    for (int j = i + 1; j < tamanho; j++)
                    {
                        if (estoque[j].preco < estoque[m].preco)
                        {
                            m = j;
                        }
                    }
                    swap(estoque[i], estoque[m]);
                }
                break;
            }

            case 3:
            {
                int tamanho = static_cast<int>(estoque.size());
                for (int i = 1; i < tamanho; i++)
                {
                    Produto chave = estoque[i];
                    int j = i - 1;

                    while (j >= 0 && estoque[j].nome > chave.nome)
                    {
                        estoque[j + 1] = estoque[j];
                        j = j - 1;
                    }
                    estoque[j + 1] = chave;
                }
                break;
            }

            case 4:
            {
                int tamanho = static_cast<int>(estoque.size());
                for (int i = 0; i < tamanho; i++)
                {
                    cout << estoque[i].nome << " | R$ " << estoque[i].preco << endl;
                }
                break;
            }
        }
    }
    while (opcao != 0);

    return 0;
}