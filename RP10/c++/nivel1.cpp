// Capturar erros de entrada do usuário com try/catch

#include <iostream>
#include <string>
#include <stdexcept>

class Produto {
protected:
    std::string nome;
    int estoqueReal;
    int estoqueIdeal;

public:
    Produto(std::string nome, int estoqueReal, int estoqueIdeal)
        : nome(nome), estoqueReal(estoqueReal), estoqueIdeal(estoqueIdeal) {}

    bool verificarNecessidadeCompra() {
        double limiteMinimo = estoqueIdeal * 0.20;
        return estoqueReal < limiteMinimo;
    }

    void registrarSaida(int quantidade) {
        if (quantidade <= estoqueReal) {
            estoqueReal -= quantidade;
            std::cout << "Venda realizada! Novo saldo de " << nome << ": " << estoqueReal << "\n";
        } else {
            std::cout << "ERRO: Operação Bloqueada para " << nome << "!\n";
            std::cout << "Risco de Estoque Negativo. Saldo atual: " << estoqueReal << "\n";
        }
    }
};

int main() {
    // --- Passo 1 e 3: Captura de idade com escudo try/catch ---
    // Em C++ não existe conversão automática de string para int com validação.
    // Usamos stoi(), que lança std::invalid_argument se a entrada não for numérica.
    std::cout << "=== Cadastro de Funcionário ===\n";
    try {
        std::cout << "Digite sua idade: ";
        std::string entrada;
        std::getline(std::cin, entrada);
        int idade = std::stoi(entrada); // lança invalid_argument se não for número
        std::cout << "Idade registrada: " << idade << "\n";
    } catch (const std::invalid_argument&) {
        // Equivalente ao ValueError do Python / NumberFormatException do Java
        std::cout << "Erro: Insira apenas caracteres numéricos.\n";
    }

    // --- Passo 5: Exemplo real com o estoque do Dener ---
    std::cout << "\n=== Sistema de Estoque — Sorveteria do Dener ===\n";

    Produto poteChocolate("Pote Chocolate 2L", 15, 100);
    Produto picoleLimao("Picolé de Limão", 50, 100);

    std::cout << "Chocolate precisa comprar? "
              << (poteChocolate.verificarNecessidadeCompra() ? "true" : "false") << "\n";
    std::cout << "Limão precisa comprar?     "
              << (picoleLimao.verificarNecessidadeCompra() ? "true" : "false") << "\n";

    std::cout << "\n--- Terminal de Vendas ---\n";
    try {
        std::cout << "Digite a quantidade de potes de chocolate vendidos: ";
        std::string entrada;
        std::getline(std::cin, entrada);
        int qtdVendida = std::stoi(entrada);
        poteChocolate.registrarSaida(qtdVendida);
    } catch (const std::invalid_argument&) {
        std::cout << "\n[ERRO DE SISTEMA] Operação cancelada.\n";
        std::cout << "O funcionário digitou texto. Por favor, insira apenas números (Ex: 15).\n";
    }

    return 0;
}
