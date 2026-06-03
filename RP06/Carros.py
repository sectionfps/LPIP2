class Carros:
    def __init__(self, cor, combustivel, portas):
        self.cor = cor
        self.combustivel = combustivel
        self.portas = portas

    def acelerar(self):
        print(f"O carro {self.cor} está acelerando!")

    def frear(self):
        print(f"O carro {self.cor} está freando!")

    def buzinar(self):
        print(f"O carro {self.cor} buzinou: Biiiii!")


# Instanciando 3 objetos
carro1 = Carros("Vermelho", "Gasolina", 4)
carro2 = Carros("Preto", "Diesel", 2)
carro3 = Carros("Branco", "Elétrico", 4)

carro1.acelerar()
carro1.frear()
carro1.buzinar()

print("---")

carro2.acelerar()
carro2.frear()
carro2.buzinar()

print("---")

carro3.acelerar()
carro3.frear()
carro3.buzinar()
