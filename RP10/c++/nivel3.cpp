// Antecipar falhas de I/O e gerenciar estados inexistentes

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <filesystem>   // C++17 — para verificar existência do arquivo

// NOTA: C++ não possui suporte nativo a JSON.
// Este exemplo usa strings formatadas manualmente para reproduzir o comportamento
// sem dependências externas. Em projetos reais, use a biblioteca nlohmann/json:
// https://github.com/nlohmann/json (header-only, basta incluir json.hpp)

const std::string ARQUIVO = "dados_financeiros.json";

// Simula json.dumps() — monta o cabeçalho JSON manualmente como string
std::string montarCabecalhoJson() {
    return "{\n"
           "    \"sistema\": \"Sorveteria do Dener\",\n"
           "    \"versao\": \"1.0\",\n"
           "    \"descricao\": \"Arquivo de dados financeiros gerado automaticamente pelo sistema.\",\n"
           "    \"registros\": []\n"
           "}";
}

// Verifica se o conteúdo lido tem estrutura mínima de JSON válido
bool jsonPareceMalFormado(const std::string& conteudo) {
    // Verificação simples: JSON de objeto deve começar com '{' e terminar com '}'
    if (conteudo.empty()) return true;
    size_t inicio = conteudo.find_first_not_of(" \t\n\r");
    size_t fim    = conteudo.find_last_not_of(" \t\n\r");
    return (conteudo[inicio] != '{' || conteudo[fim] != '}');
}

int main() {
    // --- Passo 1 e 2: Tentativa de leitura de arquivo inexistente ---
    // Em C++, ifstream não lança exceção por padrão ao abrir arquivo inexistente —
    // ele simplesmente falha silenciosamente. Por isso verificamos com is_open()
    // ou com std::filesystem::exists() (C++17).
    // --- Passo 3: Captura específica + lógica de fallback ---

    std::cout << "=== Sistema Financeiro — Sorveteria do Dener ===\n\n";

    try {
        std::cout << "Tentando abrir '" << ARQUIVO << "'...\n";

        // Verificação explícita de existência — equivalente ao FileNotFoundError do Python
        if (!std::filesystem::exists(ARQUIVO)) {
            throw std::runtime_error("ARQUIVO_NAO_ENCONTRADO");
        }

        std::ifstream arquivo(ARQUIVO);
        std::stringstream buffer;
        buffer << arquivo.rdbuf();
        std::string conteudo = buffer.str();

        // Verificação de JSON mal formado — equivalente ao json.JSONDecodeError
        if (jsonPareceMalFormado(conteudo)) {
            throw std::runtime_error("JSON_MAL_FORMADO");
        }

        std::cout << "Dados carregados com sucesso:\n";
        std::cout << conteudo << "\n";

    } catch (const std::runtime_error& e) {
        std::string motivo = e.what();

        if (motivo == "ARQUIVO_NAO_ENCONTRADO") {
            // Fallback: arquivo não existe → alerta + criação automática com cabeçalho
            std::cout << "[ALERTA DE SISTEMA] Arquivo '" << ARQUIVO << "' não encontrado.\n";
            std::cout << "Iniciando rotina de fallback: criando arquivo com cabeçalho padrão...\n\n";

            // std::ios::app equivale ao modo "a" do Python:
            // cria o arquivo se não existir, sem sobrescrever se existir
            std::ofstream arquivoNovo(ARQUIVO, std::ios::app);

            if (!arquivoNovo.is_open()) {
                std::cout << "[ERRO] Não foi possível criar o arquivo.\n";
            } else {
                arquivoNovo << montarCabecalhoJson();
                std::cout << "Arquivo '" << ARQUIVO << "' criado com sucesso com cabeçalho padrão.\n";
                std::cout << "Execute o programa novamente para carregar os dados.\n";
            }
            // arquivoNovo fechado automaticamente pelo destrutor (RAII)

        } else if (motivo == "JSON_MAL_FORMADO") {
            std::cout << "[ERRO] O arquivo '" << ARQUIVO
                      << "' existe mas está corrompido ou mal formatado.\n";
        } else {
            std::cout << "[ERRO] Falha inesperada: " << motivo << "\n";
        }
    }

    // Bloco "finally" simulado — executa sempre
    std::cout << "\nRotina de leitura finalizada, recursos liberados.\n";

    return 0;
}
