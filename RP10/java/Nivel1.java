// Capturar erros de entrada do usuário com try/catch

import java.util.Scanner;

class Produto {
    protected String nome;
    protected int estoqueReal;
    protected int estoqueIdeal;

    public Produto(String nome, int estoqueReal, int estoqueIdeal) {
        this.nome = nome;
        this.estoqueReal = estoqueReal;
        this.estoqueIdeal = estoqueIdeal;
    }

    public boolean verificarNecessidadeCompra() {
        double limiteMinimo = this.estoqueIdeal * 0.20;
        return this.estoqueReal < limiteMinimo;
    }

    public void registrarSaida(int quantidade) {
        if (quantidade <= this.estoqueReal) {
            this.estoqueReal -= quantidade;
            System.out.println("Venda realizada! Novo saldo de " + this.nome + ": " + this.estoqueReal);
        } else {
            System.out.println("ERRO: Operação Bloqueada para " + this.nome + "!");
            System.out.println("Risco de Estoque Negativo. Saldo atual: " + this.estoqueReal);
        }
    }
}

public class Nivel1 {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);

        // --- Passo 1 e 3: Captura de idade com escudo try/catch ---
        System.out.println("=== Cadastro de Funcionário ===");
        try {
            System.out.print("Digite sua idade: ");
            int idade = Integer.parseInt(scanner.nextLine());
            System.out.println("Idade registrada: " + idade);
        } catch (NumberFormatException e) {
            // Em Java, parseInt lança NumberFormatException no lugar do ValueError do Python
            System.out.println("Erro: Insira apenas caracteres numéricos.");
        }

        // --- Passo 5: Exemplo real com o estoque do Dener ---
        System.out.println("\n=== Sistema de Estoque — Sorveteria do Dener ===");

        Produto poteChocolate = new Produto("Pote Chocolate 2L", 15, 100);
        Produto picoleLimao   = new Produto("Picolé de Limão", 50, 100);

        System.out.println("Chocolate precisa comprar? " + poteChocolate.verificarNecessidadeCompra());
        System.out.println("Limão precisa comprar?     " + picoleLimao.verificarNecessidadeCompra());

        System.out.println("\n--- Terminal de Vendas ---");
        try {
            System.out.print("Digite a quantidade de potes de chocolate vendidos: ");
            int qtdVendida = Integer.parseInt(scanner.nextLine());
            poteChocolate.registrarSaida(qtdVendida);
        } catch (NumberFormatException e) {
            System.out.println("\n[ERRO DE SISTEMA] Operação cancelada.");
            System.out.println("O funcionário digitou texto. Por favor, insira apenas números (Ex: 15).");
        }

        scanner.close();
    }
}
