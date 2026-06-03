#include <iostream>
#include <string>
using namespace std;

class Insumo {
private:
    string nome;
    int quantidade;
    int mesValidade;

public:
    // Construtor — nenhum insumo entra sem nome e validade
    Insumo(string nome, int quantidade, int mesValidade) {
        this->nome = nome;
        this->quantidade = quantidade;
        this->mesValidade = 0; // valor neutro antes da validação
        setMesValidade(mesValidade); // já passa pelo filtro
    }

    // --- Getters ---
    string getNome() { return nome; }
    int getQuantidade() { return quantidade; }
    int getMesValidade() { return mesValidade; }

    // --- Setter com validação (Passo 2) ---
    void setMesValidade(int mes) {
        if (mes < 1 || mes > 12) {
            cout << "ALERTA: Mês '" << mes << "' é inválido! Digite um valor entre 1 e 12. Valor não alterado." << endl;
        } else {
            this->mesValidade = mes;
        }
    }

    // --- Trava de segurança final (Passo 3) ---
    bool estaValido(int mesAtual) {
        if (this->mesValidade < mesAtual) {
            cout << "ALERTA: Risco de Amendoim Murcho! Produto Vencido (" << nome << ")" << endl;
            return false;
        }
        return true;
    }

    void exibir() {
        cout << "Insumo: " << nome << " | Qtd: " << quantidade << " | Validade: mês " << mesValidade << endl;
    }
};

int main() {
    cout << "=== Cadastro de Insumos ===" << endl << endl;

    Insumo insumo1("Amendoim", 50, 8);          // válido
    Insumo insumo2("Leite Condensado", 30, 3);  // vencido
    Insumo insumo3("Chocolate", 20, 13);        // mês inválido

    insumo1.exibir();
    insumo2.exibir();
    insumo3.exibir();

    cout << "\n=== Verificação de Validade (mês atual: 6) ===" << endl << endl;

    int mesAtual = 6;
    insumo1.estaValido(mesAtual);
    insumo2.estaValido(mesAtual);

    cout << "\n=== Tentativa de alterar mês para valor inválido ===" << endl << endl;
    insumo1.setMesValidade(-1);
    insumo1.setMesValidade(13);
    insumo1.exibir(); // deve continuar com mês 8

    return 0;
}
