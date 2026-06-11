#include <iostream>
#include <string>
#include <utility> // Para o std::swap

using namespace std;

// Classe que representa a entidade de dados (Elemento do vetor)
class Aluno {
public:
    string nome;
    float nota;

    // Construtor padrão (necessário para inicializar arrays dinâmicos)
    Aluno() : nome(""), nota(0.0) {}

    Aluno(string nomeAluno, float notaAlun) : nome(nomeAluno), nota(notaAlun) {}
};

// Classe Controladora/Gerenciadora da Estrutura
class Turma {
private:
    Aluno* alunos;       // Ponteiro para o vetor dinâmico de Alunos
    int capacidade;      // Tamanho máximo alocado para o vetor
    int quantidadeAtual; // Quantos elementos já foram inseridos

public:
    // Construtor: Aloca o espaço na memória Heap baseado na capacidade informada
    Turma(int cap) : capacidade(cap), quantidadeAtual(0) {
        alunos = new Aluno[capacidade];
    }

    // Destrutor: Libera a memória do vetor dinâmico (Usa delete[] por ser um array)
    ~Turma() {
        delete[] alunos;
        cout << "\n[Destrutor] Memoria do vetor de alunos liberada." << endl;
    }

    // Método para inserir um elemento no vetor
    void adicionarAluno(string nome, float nota) {
        if (quantidadeAtual >= capacidade) {
            cout << "Erro: A turma ja esta cheia!" << endl;
            return;
        }
        // Cria o objeto Aluno diretamente na posição livre do vetor
        alunos[quantidadeAtual] = Aluno(nome, nota);
        quantidadeAtual++;
    }

    // 1. Selection Sort: Ordenar por Nota de forma Decrescente (Maior -> Menor)
    void ordenarPorSelecao() {
        for (int i = 0; i < quantidadeAtual - 1; i++) {
            int idx_maior = i; // Guarda o índice do aluno com maior nota

            // Procura o maior elemento no restante do vetor
            for (int j = i + 1; j < quantidadeAtual; j++) {
                if (alunos[j].nota > alunos[idx_maior].nota) {
                    idx_maior = j;
                }
            }
            // Faz a troca (swap) de todo o objeto Aluno apenas uma vez por rodada
            if (idx_maior != i) {
                swap(alunos[i], alunos[idx_maior]);
            }
        }
        cout << "\n>> Turma ordenada por nota (Decrescente) via Selection Sort! <<" << endl;
    }

    // 2. Insertion Sort: Ordenar por Nome em Ordem Alfabética (Crescente)
    void ordenarPorInsercao() {
        for (int i = 1; i < quantidadeAtual; i++) {
            Aluno chave = alunos[i]; // Guarda o elemento atual (carta do baralho)
            int j = i - 1;

            // Desloca os elementos que são "maiores" alfabeticamente que a chave
            while (j >= 0 && alunos[j].nome > chave.nome) {
                alunos[j + 1] = alunos[j];
                j--;
            }
            // Insere a chave na sua posição correta encontrada
            alunos[j + 1] = chave;
        }
        cout << "\n>> Turma ordenada por nome (Alfabetica) via Insertion Sort! <<" << endl;
    }

    // Exibe todos os alunos da turma
    void exibirTurma() {
        if (quantidadeAtual == 0) {
            cout << "Turma sem alunos cadastrados." << endl;
            return;
        }
        cout << "-----------------------------------" << endl;
        for (int i = 0; i < quantidadeAtual; i++) {
            cout << "Nome: " << alunos[i].nome << " | Nota: " << alunos[i].nota << endl;
        }
        cout << "-----------------------------------" << endl;
    }
};

// Fluxo principal de testes
int main() {
    // Instanciando uma turma para até 5 alunos
    Turma ads(5);

    ads.adicionarAluno("Mateus", 9.5);
    ads.adicionarAluno("Ana", 8.0);
    ads.adicionarAluno("Bruno", 10.0);
    ads.adicionarAluno("Zeca", 7.5);
    ads.adicionarAluno("Carla", 9.0);

    cout << "Turma Original (Ordem de Insercao):" << endl;
    ads.exibirTurma();

    // Testando o Selection Sort (Notas)
    ads.ordenarPorSelecao();
    ads.exibirTurma();

    // Testando o Insertion Sort (Nomes)
    ads.ordenarPorInsercao();
    ads.exibirTurma();

    return 0;
}