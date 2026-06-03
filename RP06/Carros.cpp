#include <iostream>
#include <string>
using namespace std;

class Carros {
public:
    string cor;
    string combustivel;
    int portas;

    Carros(string cor, string combustivel, int portas) {
        this->cor = cor;
        this->combustivel = combustivel;
        this->portas = portas;
    }

    void acelerar() {
        cout << "O carro " << cor << " está acelerando!" << endl;
    }

    void frear() {
        cout << "O carro " << cor << " está freando!" << endl;
    }

    void buzinar() {
        cout << "O carro " << cor << " buzinou: Biiiii!" << endl;
    }
};

int main() {
    Carros carro1("Vermelho", "Gasolina", 4);
    Carros carro2("Preto", "Diesel", 2);
    Carros carro3("Branco", "Eletrico", 4);

    carro1.acelerar();
    carro1.frear();
    carro1.buzinar();

    cout << "---" << endl;

    carro2.acelerar();
    carro2.frear();
    carro2.buzinar();

    cout << "---" << endl;

    carro3.acelerar();
    carro3.frear();
    carro3.buzinar();

    return 0;
}
