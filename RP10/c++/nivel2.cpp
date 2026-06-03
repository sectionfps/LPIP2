// Gravar dados localmente com fechamento seguro de I/O

#include <iostream>
#include <fstream>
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

    std::string registrarSaida(int quantidade) {
        if (quantidade <= estoqueReal) {
            estoqueReal -= quantidade;
            return "Venda realizada! Novo saldo de " + nome + ": " + std::to_string(estoqueReal);
        } else {
            return "ERRO: Operação Bloqueada para " + nome + "! "
                 + "Risco de Estoque Negativo. Saldo atual: " + std::to_string(estoqueReal);
        }
    }
};

int main() {
    Produto poteChocolate("Pote Chocolate 2L", 15, 100);
    Produto picoleLimao("Picolé de Limão", 50, 100);

    // --- Passo 1: Gravar log com fechamento automático por RAII ---
    // Em C++, o equivalente ao "with open()" do Python e ao "try-with-resources" do Java
    // é o princípio RAII: o destrutor de std::ofstream fecha o arquivo automaticamente
    // quando o objeto sai de escopo — mesmo que ocorra uma exceção.
    std::cout << "=== Gravando log do sistema ===\n\n";

    {
        // Bloco de escopo explícito: garante que o arquivo seja fechado ao final
        std::ofstream arquivoLog("log_sistema.txt");

        if (!arquivoLog.is_open()) {
            std::cout << "[ERRO] Não foi possível abrir o arquivo para escrita.\n";
            return 1;
        }

        arquivoLog << "=== LOG DO SISTEMA — SORVETERIA DO DENER ===\n\n";

        bool resultadoChocolate = poteChocolate.verificarNecessidadeCompra();
        bool resultadoLimao     = picoleLimao.verificarNecessidadeCompra();

        arquivoLog << "Chocolate precisa comprar? " << (resultadoChocolate ? "true" : "false") << "\n";
        arquivoLog << "Limão precisa comprar?     " << (resultadoLimao     ? "true" : "false") << "\n\n";

        std::string saida = poteChocolate.registrarSaida(5);
        arquivoLog << "Operação de venda: " << saida << "\n";
        std::cout << saida << "\n";

    } // <- arquivoLog.close() é chamado automaticamente aqui pelo destrutor (RAII)

    std::cout << "Arquivo log_sistema.txt gravado com sucesso.\n\n";

    // --- Passo 2: Simulação de envio com try/catch/bloco finally manual ---
    // C++ não possui bloco "finally" nativo como Python e Java.
    // A solução idiomática é usar RAII ou simplesmente colocar o código de limpeza
    // tanto no catch quanto após o bloco try. Aqui simulamos o comportamento com
    // uma flag para deixar o fluxo equivalente ao original.
    std::cout << "=== Simulando envio do log para servidor ===\n\n";

    try {
        // Simulando uma falha de envio (ex: servidor offline)
        throw std::runtime_error("Servidor de backup offline.");
        std::cout << "Log enviado com sucesso!\n"; // não será atingida
    } catch (const std::runtime_error& e) {
        std::cout << "[AVISO] Falha no envio: " << e.what() << "\n";
        std::cout << "O log foi mantido localmente em log_sistema.txt.\n";
    }

    // Bloco "finally" simulado: executa sempre, após o try/catch
    std::cout << "\nRotina de persistência finalizada, recursos liberados.\n";

    return 0;
}
