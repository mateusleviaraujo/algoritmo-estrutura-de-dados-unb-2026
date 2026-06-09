#include <iostream>
#include <string>

using namespace std;

// Cada nó representa uma palavra no editor
class Palavra {
public:
    string texto;
    Palavra* anterior;
    Palavra* proximo;

    Palavra(string t)
    {
        this->texto = t;
        this->anterior = nullptr;
        this->proximo = nullptr;
    }
};

class EditorCode {
private:
    Palavra* inicio;
    Palavra* fim;
    Palavra* cursor; // Aponta para a palavra onde o usuário está posicionado

public:
    EditorCode()
    {
        this->inicio = nullptr;
        this->fim = nullptr;
        this->cursor = nullptr;
    }

    // Adiciona uma palavra após a posição atual do cursor
    void digitarPalavra(string t)
    {
        Palavra* nova = new Palavra(t);

        if (this->inicio == nullptr)
        {
            inicio = nova;
            fim = nova;
            cursor = nova;
        }
        else
        {
            if (this->cursor == this->fim)
            {
                this->fim->proximo = nova;
                nova->anterior = this->fim;
                this->fim = nova;
                this->cursor = nova;
            }
            else
            {
                nova->proximo = this->cursor->proximo;
                nova->anterior = this->cursor;

                if (this->cursor->proximo != nullptr)
                {
                    this->cursor->proximo->anterior = nova;
                }

                this->cursor->proximo = nova;
                this->cursor = nova;
            }
        }
    }

    // Move o cursor para uma palavra específica baseada no índice (0, 1, 2...)
    void posicionarCursor(int indice)
    {
        Palavra* temp = this->inicio;
        int cont = 0;

        while (temp != nullptr && cont < indice)
        {
            temp = temp->proximo;
            cont = cont + 1;
        }

        if (temp != nullptr)
        {
            this->cursor = temp;
            cout << "Cursor posicionado na palavra: [" << this->cursor->texto << "]" << endl;
        }
        else
        {
            cout << "Posicao invalida." << endl;
        }
    }

    // Altera o conteúdo da palavra onde o cursor está parado
    void corrigirPalavra(string novoTexto)
    {
        if (this->cursor != nullptr)
        {
            cout << "Corrigindo '" << this->cursor->texto << "' para '" << novoTexto << "'" << endl;
            this->cursor->texto = novoTexto;
        }
        else
        {
            cout << "Nao ha palavra selecionada para corrigir." << endl;
        }
    }

    // Percorre a lista e exibe o texto completo
    void exibirTexto()
    {
        Palavra* temp = this->inicio;

        cout << endl;
        cout << "--- Documento ---" << endl;

        while (temp != nullptr)
        {
            if (temp == this->cursor)
            {
                cout << "|";
            }

            cout << temp->texto << " ";
            temp = temp->proximo;
        }

        cout << endl;
        cout << "-----------------" << endl;
        cout << endl;
    }
};

int main()
{
    EditorCode editor;

    // Simulando digitação
    editor.digitarPalavra("int");
    editor.digitarPalavra("main()");
    editor.digitarPalavra("{");
    editor.digitarPalavra("return");
    editor.digitarPalavra("0;");

    editor.exibirTexto();

    // Movendo o cursor para a palavra "main()" (índice 1)
    editor.posicionarCursor(1);

    // Corrigindo um erro
    editor.corrigirPalavra("main(void)");

    // Inserindo algo no meio