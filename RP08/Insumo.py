class Insumo:
    def __init__(self, nome, quantidade, mes_validade):
        self.__nome = nome
        self.__quantidade = quantidade
        self.__mes_validade = None
        self.set_mes_validade(mes_validade)  # já passa pelo filtro no construtor

    # --- Getters ---
    def get_nome(self):
        return self.__nome

    def get_quantidade(self):
        return self.__quantidade

    def get_mes_validade(self):
        return self.__mes_validade

    # --- Setter com validação (Passo 2) ---
    def set_mes_validade(self, mes):
        if mes < 1 or mes > 12:
            print(f"ALERTA: Mês '{mes}' é inválido! Digite um valor entre 1 e 12. Valor não alterado.")
        else:
            self.__mes_validade = mes

    # --- Trava de segurança final (Passo 3) ---
    def esta_valido(self, mes_atual):
        if self.__mes_validade < mes_atual:
            print(f"ALERTA: Risco de Amendoim Murcho! Produto Vencido ({self.__nome})")
            return False
        return True

    def exibir(self):
        print(f"Insumo: {self.__nome} | Qtd: {self.__quantidade} | Validade: mês {self.__mes_validade}")


# ==============================
# Testes
# ==============================
print("=== Cadastro de Insumos ===\n")

insumo1 = Insumo("Amendoim", 50, 8)       # válido
insumo2 = Insumo("Leite Condensado", 30, 3)  # vencido (mês 3, estamos no 6)
insumo3 = Insumo("Chocolate", 20, 13)     # mês inválido

insumo1.exibir()
insumo2.exibir()
insumo3.exibir()

print("\n=== Verificação de Validade (mês atual: 6) ===\n")

MES_ATUAL = 6

insumo1.esta_valido(MES_ATUAL)
insumo2.esta_valido(MES_ATUAL)

print("\n=== Tentativa de alterar mês para valor inválido ===\n")
insumo1.set_mes_validade(-1)
insumo1.set_mes_validade(13)
insumo1.exibir()  # deve continuar com mês 8
