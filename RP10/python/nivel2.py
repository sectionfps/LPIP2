
# Gravar dados localmente com fechamento seguro de I/O

class Produto:
    def __init__(self, nome, estoque_real, estoque_ideal):
        self._nome = nome
        self._estoque_real = estoque_real
        self._estoque_ideal = estoque_ideal

    def verificar_necessidade_compra(self):
        limite_minimo = self._estoque_ideal * 0.20
        return self._estoque_real < limite_minimo

    def registrar_saida(self, quantidade):
        if quantidade <= self._estoque_real:
            self._estoque_real -= quantidade
            return f"Venda realizada! Novo saldo de {self._nome}: {self._estoque_real}"
        else:
            return (f"ERRO: Operação Bloqueada para {self._nome}! "
                    f"Risco de Estoque Negativo. Saldo atual: {self._estoque_real}")


pote_chocolate = Produto("Pote Chocolate 2L", 15, 100)
picole_limao   = Produto("Picolé de Limão", 50, 100)

# --- Passo 1: Gravar log com gerenciador de contexto ---
# O bloco "with" garante que o arquivo seja fechado automaticamente,
# mesmo que ocorra um erro durante a escrita.
print("=== Gravando log do sistema ===\n")

with open("log_sistema.txt", "w") as arquivo_log:
    arquivo_log.write("=== LOG DO SISTEMA — SORVETERIA DO DENER ===\n\n")

    resultado_chocolate = pote_chocolate.verificar_necessidade_compra()
    resultado_limao     = picole_limao.verificar_necessidade_compra()

    arquivo_log.write(f"Chocolate precisa comprar? {resultado_chocolate}\n")
    arquivo_log.write(f"Limão precisa comprar?     {resultado_limao}\n\n")

    saida = pote_chocolate.registrar_saida(5)
    arquivo_log.write(f"Operação de venda: {saida}\n")
    print(saida)

print("Arquivo log_sistema.txt gravado com sucesso.\n")

# --- Passo 2: Simulação de envio com try/except/finally ---
# O bloco finally SEMPRE executa, independente de sucesso ou falha.
print("=== Simulando envio do log para servidor ===\n")

try:
    # Simulando uma falha de envio (ex: servidor offline)
    raise ConnectionError("Servidor de backup offline.")
    print("Log enviado com sucesso!")  # esta linha não será atingida
except ConnectionError as e:
    print(f"[AVISO] Falha no envio: {e}")
    print("O log foi mantido localmente em log_sistema.txt.")
finally:
    # Esta linha SEMPRE executa — conexão aberta ou não
    print("\nRotina de persistência finalizada, recursos liberados.")
