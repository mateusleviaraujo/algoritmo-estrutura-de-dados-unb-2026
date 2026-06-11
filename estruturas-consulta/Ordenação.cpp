#include <iostream>
#include <string>
#include <utility> // Para std::swap
using namespace std;

class VetorOrdenado {
private:
    int* dados;         // Vetor dinâmico
    int capacidade;     // Tamanho máximo
    int tamAtual;       // Elementos inseridos

public:
    VetorOrdenado(int cap) : capacidade(cap), tamAtual(0) {
        dados = new int[capacidade];
    }

    ~VetorOrdenado() {
        delete[] dados; // Atenção aos colchetes no delete de arrays!
    }

    void adicionar(int valor) {
        if (tamAtual < capacidade) {
            dados[tamAtual++] = valor;
        }
    }

    // SELECTION SORT (Crescente) - Procura o menor e joga pro início
    void selectionSort() {
        for (int i = 0; i < tamAtual - 1; i++) {
            int idxMenor = i;
            for (int j = i + 1; j < tamAtual; j++) {
                if (dados[j] < dados[idxMenor]) { // Mude para > se quiser decrescente
                    idxMenor = j;
                }
            }
            if (idxMenor != i) swap(dados[i], dados[idxMenor]);
        }
    }

    // INSERTION SORT (Crescente) - Arrasta elementos maiores para a direita
    void insertionSort() {
        for (int i = 1; i < tamAtual; i++) {
            int chave = dados[i];
            int j = i - 1;
            while (j >= 0 && dados[j] > chave) { // Mude para < se quiser decrescente
                dados[j + 1] = dados[j];
                j--;
            }
            dados[j + 1] = chave;
        }
    }
};