#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Aluno{
    private:
    string nome;
    double matricula;
    string curso;

    
    public:
    Aluno(string n, double m, string c){
        nome = n;
        matricula = m;
        curso = c;
    }


    void cadastrando(vector<Aluno> alunos[], Aluno aluno){
        nome = aluno.nome;
        matricula = aluno.matricula;
        curso = aluno.curso;
        alunos->push_back(aluno);
    }
    void imprimindo(vector<Aluno> alunos[3]){
        for (int i = 0; i < 3; i++)
        {
            cout << "Nome: " << nome << endl;
            cout << "Matricula: " << matricula << endl;
            cout << "Curso: " << curso << endl;
            cout << "-----------------------------" << endl;
        }        
    }
};


int main(){
    vector<Aluno> alunos[3] = {};
    Aluno aluno("Mateus", 123456789, "Engenharia de Redes");
    Aluno aluno2("Levi", 987654321, "Engenharia de Software");
    aluno.cadastrando(alunos, aluno);
    aluno2.cadastrando(alunos, aluno2);
    aluno.imprimindo(alunos);
    
    return 0;
}