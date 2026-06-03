
# Antecipar falhas de I/O e gerenciar estados inexistentes

import json

ARQUIVO = "dados_financeiros.json"

# --- Passo 1 e 2: Tentativa de leitura de arquivo inexistente ---
# Se o arquivo não existir, Python lança FileNotFoundError.
# --- Passo 3: Captura específica + lógica de fallback ---

print("=== Sistema Financeiro — Sorveteria do Dener ===\n")

try:
    print(f"Tentando abrir '{ARQUIVO}'...")
    with open(ARQUIVO, "r") as arquivo:
        dados = json.load(arquivo)
        print("Dados carregados com sucesso:")
        print(json.dumps(dados, indent=4, ensure_ascii=False))

except FileNotFoundError:
    # Fallback: arquivo não existe → alerta + criação automática com cabeçalho
    print(f"[ALERTA DE SISTEMA] Arquivo '{ARQUIVO}' não encontrado.")
    print("Iniciando rotina de fallback: criando arquivo com cabeçalho padrão...\n")

    cabecalho = {
        "sistema": "Sorveteria do Dener",
        "versao": "1.0",
        "descricao": "Arquivo de dados financeiros gerado automaticamente pelo sistema.",
        "registros": []
    }

    # Modo "a" (append) — cria o arquivo se não existir, sem sobrescrever se existir
    with open(ARQUIVO, "a") as arquivo_novo:
        arquivo_novo.write(json.dumps(cabecalho, indent=4, ensure_ascii=False))

    print(f"Arquivo '{ARQUIVO}' criado com sucesso com cabeçalho padrão.")
    print("Execute o programa novamente para carregar os dados.")

except json.JSONDecodeError:
    print(f"[ERRO] O arquivo '{ARQUIVO}' existe mas está corrompido ou mal formatado.")

finally:
    print("\nRotina de leitura finalizada, recursos liberados.")
