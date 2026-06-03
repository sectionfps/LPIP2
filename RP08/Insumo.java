public class Insumo {

    // Atributos privados (encapsulamento)
    private String nome;
    private int quantidade;
    private int mesValidade;

    // Construtor — nenhum insumo entra sem nome e validade
    public Insumo(String nome, int quantidade, int mesValidade) {
        this.nome = nome;
        this.quantidade = quantidade;
        this.mesValidade = 0; // valor neutro antes da validação
        setMesValidade(mesValidade); // já passa pelo filtro
    }

    // --- Getters ---
    public String getNome() { return nome; }
    public int getQuantidade() { return quantidade; }
    public int getMesValidade() { return mesValidade; }

    // --- Setter com validação (Passo 2) ---
    public void setMesValidade(int mes) {
        if (mes < 1 || mes > 12) {
            System.out.println("ALERTA: Mês '" + mes + "' é inválido! Digite um valor entre 1 e 12. Valor não alterado.");
        } else {
            this.mesValidade = mes;
        }
    }

    // --- Trava de segurança final (Passo 3) ---
    public boolean estaValido(int mesAtual) {
        if (this.mesValidade < mesAtual) {
            System.out.println("ALERTA: Risco de Amendoim Murcho! Produto Vencido (" + nome + ")");
            return false;
        }
        return true;
    }

    public void exibir() {
        System.out.println("Insumo: " + nome + " | Qtd: " + quantidade + " | Validade: mês " + mesValidade);
    }

    // --- Main ---
    public static void main(String[] args) {
        System.out.println("=== Cadastro de Insumos ===\n");

        Insumo insumo1 = new Insumo("Amendoim", 50, 8);          // válido
        Insumo insumo2 = new Insumo("Leite Condensado", 30, 3);  // vencido
        Insumo insumo3 = new Insumo("Chocolate", 20, 13);        // mês inválido

        insumo1.exibir();
        insumo2.exibir();
        insumo3.exibir();

        System.out.println("\n=== Verificação de Validade (mês atual: 6) ===\n");

        int mesAtual = 6;
        insumo1.estaValido(mesAtual);
        insumo2.estaValido(mesAtual);

        System.out.println("\n=== Tentativa de alterar mês para valor inválido ===\n");
        insumo1.setMesValidade(-1);
        insumo1.setMesValidade(13);
        insumo1.exibir(); // deve continuar com mês 8
    }
}
