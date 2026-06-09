#include <iostream>
#include <vector>

using namespace std;

void imprimir(const vector<float>& v)
{
    for (int i = 0; i < static_cast<int>(v.size()); i++)
    {
        float x = v[i];
        cout << "[" << x << "] ";
    }

    cout << endl;
}

int main()
{
    vector<float> notas;
    int opcao = 0;

    do
    {
        cout << "\n--- ORGANIZADOR DE NOTAS ---\n";
        cout << "1 - Inserir notas\n";
        cout << "2 - Selection Sort\n";
        cout << "3 - Insertion Sort\n";
        cout << "4 - Mostrar notas\n";
        cout << "0 - Sair\n";
        cout << "Opcao: ";
        cin >> opcao;

        switch (opcao)
        {
            case 1:
            {
                float n = 0.0f;

                cout << "Digite a nota: ";
                cin >> n;

                notas.push_back(n);

                break;
            }

            case 2:
            {
                for (int i = 0; i < static_cast<int>(notas.size()) - 1; i++)
                {
                    int m = i;

                    for (int j = i + 1; j < static_cast<int>(notas.size()); j++)
                    {
                        if (notas[j] < notas[m])
                        {
                            m = j;
                        }
                    }

                    swap(notas[i], notas[m]);

                    cout << "Passo " << i + 1 << ": ";
                    imprimir(notas);
                }

                break;
            }

            case 3:
            {
                for (int i = 1; i < static_cast<int>(notas.size()); i++)
                {
                    float chave = notas[i];
                    int j = i - 1;

                    while (j >= 0 && notas[j] > chave)
                    {
                        notas[j + 1] = notas[j];
                        j = j - 1;
                    }

                    notas[j + 1] = chave;

                    cout << "Passo " << i << ": ";
                    imprimir(notas);
                }

                break;
            }

            case 4:
            {
                imprimir(notas);
                break;
            }
        }
    }
    while (opcao != 0);

    return 0;
}