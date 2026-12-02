#include "cine.h"

#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand((unsigned)time(0));

    inicializarSalas();

    cout << "=============================================\n";
    cout << "        CINE PUEBLO - Sistema de Boletos\n";
    cout << "   Funciones unicamente a las 8:00 PM\n";
    cout << "      (una pelicula por sala, al dia)\n";
    cout << "=============================================\n";

    while (true) {
        cout << "\n============ MENU PRINCIPAL ============\n";
        cout << "1) Consultar cartelera\n";
        cout << "2) Consultar sala\n";
        cout << "3) Consultar boleto vendido\n";
        cout << "4) Vender boleto\n";
        cout << "5) Salir\n";

        int opcion = leerEntero("Elija una opcion (1-5): ", 1, 5);

        if (opcion == 1) {
            consultarCartelera();
        } else if (opcion == 2) {
            consultarSala();
        } else if (opcion == 3) {
            consultarBoleto();
        } else if (opcion == 4) {
            venderBoleto();
        } else {
            break;
        }
    }

    cout << "\n¡Gracias por usar CINE PUEBLO!\n";
    return 0;
}
