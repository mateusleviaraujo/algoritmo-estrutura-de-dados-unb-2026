#include <iostream>
#include <string>

using namespace std;

class AgendaTelefonica{
    private:
    string nome;
    string telefone; 
    
    public:
    AgendaTelefonica(string n, string t){
        nome = n;
        telefone = t;
    }

    void imprimindo(){
        cout << "Nome: " << nome << endl;
        cout << "Telefone: " << telefone << endl;
    }
};


int main(){
    AgendaTelefonica agenda("Mateus", "123456789");
    agenda.imprimindo();
    return 0;
}