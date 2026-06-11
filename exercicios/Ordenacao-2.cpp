#include <iostream>
#include <string>
#include <utility> // Para o std::swap

using namespace std;


class Ordenador{
private:
    int dados[10];
    int tamAtual;

public:
    Ordenador() : tamAtual(0){};

    void adicionar(int valor){
        if (tamAtual >= 10) {
            cout << "Vetor cheio!" << endl;
            return;
        }
        dados[tamAtual] = valor;
        tamAtual++;
    }
    
    void selectionSortCrescente(){
        for (int i = 0; i < tamAtual - 1; i++) {
            int idxMenor = i; // Assume que o atual é o menor

            // Varre o restante do vetor procurando alguém menor ainda
            for (int j = i + 1; j < tamAtual; j++) {
                if (dados[j] < dados[idxMenor]) {
                    idxMenor = j; // Atualiza o índice do menor encontrado
                }
            }
            // Se encontrou um menor, faz a troca de posição
            if (idxMenor != i) {
                swap(dados[i], dados[idxMenor]);
            }
        }
        cout << "\n[Selection Sort] Vetor ordenado!" << endl;
    }
    
    void insertionSortCrescente(){
        for (int i = 1; i < tamAtual; i++) {
            int chave = dados[i]; // Guarda o elemento atual a ser inserido
            int j = i - 1;

            // Arrasta os elementos maiores que a chave para a direita
            while (j >= 0 && dados[j] > chave) {
                dados[j + 1] = dados[j];
                j--;
            }
            // Coloca a chave na posição correta que ficou vaga
            dados[j + 1] = chave;
        }
        cout << "\n[Insertion Sort] Vetor ordenado!" << endl;
    }

    void exibir(){
        if (tamAtual == 0) {
            cout << "Vetor vazio." << endl;
            return;
        }
        for (int i = 0; i < tamAtual; i++) {
            cout << dados[i] << " ";
        }
        cout << endl;
    }
};
int main(){
Ordenador v1;
    v1.adicionar(7);
    v1.adicionar(2);
    v1.adicionar(5);
    v1.adicionar(1);

    cout << "Vetor 1 Original: ";
    v1.exibir();
    v1.selectionSortCrescente();
    cout << "Vetor 1 Ordenado: ";
    v1.exibir();

    // Testando Insertion Sort
    Ordenador v2;
    v2.adicionar(9);
    v2.adicionar(3);
    v2.adicionar(8);
    v2.adicionar(4);

    cout << "\nVetor 2 Original: ";
    v2.exibir();
    v2.insertionSortCrescente();
    cout << "Vetor 2 Ordenado: ";
    v2.exibir();

    return 0;
}