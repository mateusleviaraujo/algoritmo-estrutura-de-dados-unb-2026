#include <iostream>
#include <vector>

using namespace std;

int main()
{
    vector<int> nums;
    int opcao = 0;

    do
    {
        cout << "\n--- MANIPULADOR DE INTEIROS ---\n";
        cout << "1: Inserir numeros\n";
        cout << "2: Selection Sort (Crescente)\n";
        cout << "3: Insertion Sort (Decrescente)\n";
        cout << "4: Exibir\n";
        cout << "0: Sair\n";
        cout << "Escolha: ";
        cin >> opcao;

        switch (opcao)
        {
            case 1:
            {
                int v = 0;
                cout << "Valor: ";
                cin >> v;
                nums.push_back(v);
                break;
            }

            case 2:
            {
                int tamanho = static_cast<int>(nums.size());
                for (int i = 0; i < tamanho - 1; i++)
                {
                    int min = i;
                    for (int j = i + 1; j < tamanho; j++)
                    {
                        if (nums[j] < nums[min])
                        {
                            min = j;
                        }
                    }
                    swap(nums[i], nums[min]);
                }
                break;
            }

            case 3:
            {
                int tamanho = static_cast<int>(nums.size());
                for (int i = 1; i < tamanho; i++)
                {
                    int chave = nums[i];
                    int j = i - 1;

                    while (j >= 0 && nums[j] < chave)
                    {
                        nums[j + 1] = nums[j];
                        j = j - 1;
                    }
                    nums[j + 1] = chave;
                }
                break;
            }

            case 4:
            {
                int tamanho = static_cast<int>(nums.size());
                for (int i = 0; i < tamanho; i++)
                {
                    cout << nums[i] << " ";
                }
                cout << endl;
                break;
            }
        }
    }
    while (opcao != 0);

    return 0;
}