public class Carros {
    String cor;
    String combustivel;
    int portas;

    public Carros(String cor, String combustivel, int portas) {
        this.cor = cor;
        this.combustivel = combustivel;
        this.portas = portas;
    }

    public void acelerar() {
        System.out.println("O carro " + cor + " está acelerando!");
    }

    public void frear() {
        System.out.println("O carro " + cor + " está freando!");
    }

    public void buzinar() {
        System.out.println("O carro " + cor + " buzinou: Biiiii!");
    }

    public static void main(String[] args) {
        Carros carro1 = new Carros("Vermelho", "Gasolina", 4);
        Carros carro2 = new Carros("Preto", "Diesel", 2);
        Carros carro3 = new Carros("Branco", "Elétrico", 4);

        carro1.acelerar();
        carro1.frear();
        carro1.buzinar();

        System.out.println("---");

        carro2.acelerar();
        carro2.frear();
        carro2.buzinar();

        System.out.println("---");

        carro3.acelerar();
        carro3.frear();
        carro3.buzinar();
    }
}
