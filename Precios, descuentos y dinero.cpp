#include <iostream>
#include <iomanip>

using namespace std;

// Constantes de tarifas y descuento
const double PRECIO_NORMAL = 80.0;
const double PRECIO_DORADO = 100.0;
const double DESCUENTO_TERCERA_EDAD = 0.20; // 20%
const int EDAD_TERCERA_EDAD = 60;          // Mayores de 60 años

// Estructura para acumular los datos monetarios y de conteo
struct FinanzasCine {
    double dineroEjecucion;      // Dinero recaudado en la ejecución actual
    double dineroTotalSesion;    // Dinero acumulado de toda la sesión
    double dineroTerceraEdad;    // Dinero recaudado de clientes tercera edad

    int boletosNormales;
    int boletosDorados;

    int clientesTerceraEdad;
    int clientesNoTerceraEdad;
};

// Inicializa todos los acumuladores y contadores en cero
void inicializarFinanzas(FinanzasCine& finanzas) {
    finanzas.dineroEjecucion = 0.0;
    finanzas.dineroTotalSesion = 0.0;
    finanzas.dineroTerceraEdad = 0.0;

    finanzas.boletosNormales = 0;
    finanzas.boletosDorados = 0;

    finanzas.clientesTerceraEdad = 0;
    finanzas.clientesNoTerceraEdad = 0;
}

// Calcula el precio individual de un boleto ('N' = normal, 'D' = dorado)
double calcularPrecioBoleto(char tipoBoleto, int edad) {
    double precioBase = (tipoBoleto == 'D' || tipoBoleto == 'd') ? PRECIO_DORADO : PRECIO_NORMAL;
    bool aplicaDescuento = (edad > EDAD_TERCERA_EDAD);

    if (aplicaDescuento) {
        return precioBase * (1.0 - DESCUENTO_TERCERA_EDAD);
    }
    return precioBase;
}

// Registra un boleto vendido y actualiza contadores y acumuladores
double procesarBoleto(FinanzasCine& finanzas, char tipoBoleto, int edad) {
    double precioFinal = calcularPrecioBoleto(tipoBoleto, edad);

    finanzas.dineroEjecucion += precioFinal;
    finanzas.dineroTotalSesion += precioFinal;

    if (tipoBoleto == 'D' || tipoBoleto == 'd') {
        finanzas.boletosDorados++;
    } else {
        finanzas.boletosNormales++;
    }

    if (edad > EDAD_TERCERA_EDAD) {
        finanzas.clientesTerceraEdad++;
        finanzas.dineroTerceraEdad += precioFinal;
    } else {
        finanzas.clientesNoTerceraEdad++;
    }

    return precioFinal;
}

// Calcula el total de una compra con varios boletos (arreglos paralelos de tipo y edad)
double calcularTotalCompra(FinanzasCine& finanzas, const char tiposBoleto[], const int edades[], int cantidadBoletos) {
    double totalCompra = 0.0;

    for (int i = 0; i < cantidadBoletos; i++) {
        totalCompra += procesarBoleto(finanzas, tiposBoleto[i], edades[i]);
    }

    return totalCompra;
}

// Reinicia el dinero recaudado por ejecución si el flujo lo requiere
void reiniciarEjecucion(FinanzasCine& finanzas) {
    finanzas.dineroEjecucion = 0.0;
}

// Calcula porcentajes de tercera edad y no tercera edad
void calcularPorcentajesClientes(const FinanzasCine& finanzas, double& pctTerceraEdad, double& pctNoTerceraEdad) {
    int totalClientes = finanzas.clientesTerceraEdad + finanzas.clientesNoTerceraEdad;
    if (totalClientes > 0) {
        pctTerceraEdad = (static_cast<double>(finanzas.clientesTerceraEdad) / totalClientes) * 100.0;
        pctNoTerceraEdad = (static_cast<double>(finanzas.clientesNoTerceraEdad) / totalClientes) * 100.0;
    } else {
        pctTerceraEdad = 0.0;
        pctNoTerceraEdad = 0.0;
    }
}

// Muestra resumen de finanzas para pruebas o entrega a Katherine
void mostrarResumenFinanzas(const FinanzasCine& finanzas) {
    double pctTerceraEdad = 0.0;
    double pctNoTerceraEdad = 0.0;
    calcularPorcentajesClientes(finanzas, pctTerceraEdad, pctNoTerceraEdad);

    cout << fixed << setprecision(2);
    cout << "\n--- RESUMEN DE PRECIOS Y DINERO ---\n";
    cout << "Boletos normales vendidos: " << finanzas.boletosNormales << "\n";
    cout << "Boletos Gold vendidos:     " << finanzas.boletosDorados << "\n";
    cout << "Clientes tercera edad:     " << finanzas.clientesTerceraEdad
         << " (" << pctTerceraEdad << "%)\n";
    cout << "Clientes no tercera edad:  " << finanzas.clientesNoTerceraEdad
         << " (" << pctNoTerceraEdad << "%)\n";
    cout << "Dinero tercera edad:       L. " << finanzas.dineroTerceraEdad << "\n";
    cout << "Dinero de la ejecucion:    L. " << finanzas.dineroEjecucion << "\n";
    cout << "Dinero total de sesion:    L. " << finanzas.dineroTotalSesion << "\n";
}

// Ejemplo de prueba independiente (quitar o adaptar al integrar con el proyecto completo)
int main() {
    FinanzasCine finanzas;
    inicializarFinanzas(finanzas);

    char tipos[3] = {'N', 'D', 'N'};
    int edades[3] = {22, 65, 30};

    double total = calcularTotalCompra(finanzas, tipos, edades, 3);
    cout << fixed << setprecision(2);
    cout << "Total de la compra: L. " << total << "\n";

    mostrarResumenFinanzas(finanzas);

    return 0;
}
