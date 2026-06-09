#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Produto {
private:
    string nome;
    float preco;
public:
    Produto(string n, float p)
    {
        nome = n;
        preco = p;
    }

    string getNome() const
    {
        return nome;
    }

    float getPreco() const
    {
        return preco;
    }

    void exibir() const
    {
        cout << "Nome: " << nome << " | Preco: R$ " << preco << endl;
    }
};

int main()
{
    vector<Produto> lista;
    int opcao;

    do
    {
        cout << "\n--- MENU LISTA DE COMPRAS ---\n";
        cout << "1. Inserir Produto\n";
        cout << "2. Ordenar Nome (A-Z)\n";
        cout << "3. Ordenar Preco (Crescente)\n";
        cout << "4. Exibir Lista\n";
        cout << "0. Sair\n";
        cout << "Escolha: ";
        cin >> opcao;

        switch (opcao)
        {
            case 1:
            {
                string n;
                float p;

                cout << "Nome: ";
                cin.ignore();
                getline(cin, n);

                cout << "Preco: ";
                cin >> p;

                lista.emplace_back(n, p);
                break;
            }

            case 2:
            {
                for (int i = 0; i < (int)lista.size() - 1; i++)
                {
                    for (int j = i + 1; j < (int)lista.size(); j++)
                    {
                        if (lista[i].getNome() > lista[j].getNome())
                        {
                            swap(lista[i], lista[j]);
                        }
                    }
                }
                break;
            }

            case 3:
            {
                for (int i = 0; i < (int)lista.size() - 1; i++)
                {
                    for (int j = i + 1; j < (int)lista.size(); j++)
                    {
                        if (lista[i].getPreco() > lista[j].getPreco())
                        {
                            swap(lista[i], lista[j]);
                        }
                    }
                }
                break;
            }

            case 4:
            {
                for (int k = 0; k < (int)lista.size(); k++)
                {
                    lista[k].exibir();
                }
                break;
            }
        }
    }
    while (opcao != 0);

    return 0;
}