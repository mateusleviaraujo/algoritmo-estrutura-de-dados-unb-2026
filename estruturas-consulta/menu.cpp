#include <iostream>
#include <string>

using namespace std;

int main()
{
//---------------MENU------------------
    int opcao = 0;
    while (opcao != 5)
    {
        cout << "--- MENU ---" << endl;
        cout << "1. Adicionar Musica" << endl;
        cout << "2. Proxima Musica" << endl;
        cout << "3. Musica Anterior" << endl;
        cout << "4. Ver Musica Atual" << endl;
        cout << "5. Sair" << endl;
        cout << "Escolha uma opcao: ";

        cin >> opcao;


        switch (opcao)
        {
            case 1:
            {
                break;
            }

            case 2:
            {
                break;
            }

            case 3:
            {
                break;
            }

            case 4:
            {
                break;
            }

            case 5:
            {
                cout << "Saindo do Menu..." << endl;
                break;
            }

            default:
            {
                cout << "Opcao invalida!" << endl;
                break;
            }
        }
    }    
    return 0;
}