// Gravar dados localmente com fechamento seguro de I/O

import java.io.BufferedWriter;
import java.io.FileWriter;
import java.io.IOException;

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

    public String registrarSaida(int quantidade) {
        if (quantidade <= this.estoqueReal) {
            this.estoqueReal -= quantidade;
            return "Venda realizada! Novo saldo de " + this.nome + ": " + this.estoqueReal;
        } else {
            return "ERRO: Operação Bloqueada para " + this.nome + "! "
                 + "Risco de Estoque Negativo. Saldo atual: " + this.estoqueReal;
        }
    }
}

public class Nivel2 {
    public static void main(String[] args) {
        Produto poteChocolate = new Produto("Pote Chocolate 2L", 15, 100);
        Produto picoleLimao   = new Produto("Picolé de Limão", 50, 100);

        // --- Passo 1: Gravar log com try-with-resources ---
        // O bloco "try-with-resources" é o equivalente Java do "with open()" do Python.
        // Garante que o arquivo seja fechado automaticamente ao final do bloco,
        // mesmo que ocorra um erro durante a escrita.
        System.out.println("=== Gravando log do sistema ===\n");

        try (BufferedWriter arquivoLog = new BufferedWriter(new FileWriter("log_sistema.txt"))) {
            arquivoLog.write("=== LOG DO SISTEMA — SORVETERIA DO DENER ===\n\n");

            boolean resultadoChocolate = poteChocolate.verificarNecessidadeCompra();
            boolean resultadoLimao     = picoleLimao.verificarNecessidadeCompra();

            arquivoLog.write("Chocolate precisa comprar? " + resultadoChocolate + "\n");
            arquivoLog.write("Limão precisa comprar?     " + resultadoLimao + "\n\n");

            String saida = poteChocolate.registrarSaida(5);
            arquivoLog.write("Operação de venda: " + saida + "\n");
            System.out.println(saida);

        } catch (IOException e) {
            System.out.println("[ERRO] Falha ao gravar o arquivo: " + e.getMessage());
        }

        System.out.println("Arquivo log_sistema.txt gravado com sucesso.\n");

        // --- Passo 2: Simulação de envio com try/catch/finally ---
        // O bloco finally SEMPRE executa, independente de sucesso ou falha —
        // comportamento idêntico ao Python.
        System.out.println("=== Simulando envio do log para servidor ===\n");

        try {
            // Simulando uma falha de envio (ex: servidor offline)
            throw new RuntimeException("Servidor de backup offline.");
            // A linha abaixo não será atingida (equivalente ao Python)
        } catch (RuntimeException e) {
            // RuntimeException é o equivalente mais próximo de ConnectionError para simulações
            System.out.println("[AVISO] Falha no envio: " + e.getMessage());
            System.out.println("O log foi mantido localmente em log_sistema.txt.");
        } finally {
            // Esta linha SEMPRE executa — conexão aberta ou não
            System.out.println("\nRotina de persistência finalizada, recursos liberados.");
        }
    }
}
