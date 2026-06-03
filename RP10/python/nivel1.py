
# Capturar erros de entrada do usuário com try/except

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
            print(f"Venda realizada! Novo saldo de {self._nome}: {self._estoque_real}")
        else:
            print(f"ERRO: Operação Bloqueada para {self._nome}!")
            print(f"Risco de Estoque Negativo. Saldo atual: {self._estoque_real}")


# --- Passo 1 e 3: Captura de idade com escudo try/except ---
print("=== Cadastro de Funcionário ===")
try:
    idade = int(input("Digite sua idade: "))
    print(f"Idade registrada: {idade}")
except ValueError:
    print("Erro: Insira apenas caracteres numéricos.")

# --- Passo 5: Exemplo real com o estoque do Dener ---
print("\n=== Sistema de Estoque — Sorveteria do Dener ===")

pote_chocolate = Produto("Pote Chocolate 2L", 15, 100)
picole_limao   = Produto("Picolé de Limão", 50, 100)

print(f"Chocolate precisa comprar? {pote_chocolate.verificar_necessidade_compra()}")
print(f"Limão precisa comprar?     {picole_limao.verificar_necessidade_compra()}")

print("\n--- Terminal de Vendas ---")
try:
    qtd_vendida = int(input("Digite a quantidade de potes de chocolate vendidos: "))
    pote_chocolate.registrar_saida(qtd_vendida)
except ValueError:
    print("\n[ERRO DE SISTEMA] Operação cancelada.")
    print("O funcionário digitou texto. Por favor, insira apenas números (Ex: 15).")
