//libreria 
#include "cine.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdlib>

using namespace std;

static string nombreSala[NUM_SALAS];
static string pelicula[NUM_SALAS];
static string idioma[NUM_SALAS];
static bool pantallaArriba[NUM_SALAS];
static string textoPuerta[NUM_SALAS];
static int columnaPasillo[NUM_SALAS];
static int filasDeSala[NUM_SALAS];
static string nombreFila[NUM_SALAS][MAX_FILAS];
static int columnasDeFila[NUM_SALAS][MAX_FILAS];
static string etiqueta[NUM_SALAS][MAX_FILAS][MAX_COLUMNAS];
static bool ocupada[NUM_SALAS][MAX_FILAS][MAX_COLUMNAS];
static bool esDiscapacitado[NUM_SALAS][MAX_FILAS][MAX_COLUMNAS];

static int numBoletos = 0;
static string boletoCodigo[MAX_BOLETOS];
static int boletoSala[MAX_BOLETOS];
static int boletoPersonas[MAX_BOLETOS];
static int boletoNumAsientos[MAX_BOLETOS];
static string boletoAsientos[MAX_BOLETOS][MAX_PERSONAS];
static double boletoTotal[MAX_BOLETOS];

static string aMayusculas(string s) {
    for (size_t i = 0; i < s.size(); i++)
        s[i] = (char)toupper((unsigned char)s[i]);
    return s;
}

static string recortar(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static bool obtenerButaca(int sala, const string& et, int& f, int& c) {
    for (f = 0; f < filasDeSala[sala]; f++)
        for (c = 0; c < columnasDeFila[sala][f]; c++)
            if (etiqueta[sala][f][c] == et)
                return true;
    return false;
}

static bool esDelBoleto(const string asientosBoleto[], int cantidad,
                        const string& et) {
    for (int i = 0; i < cantidad; i++)
        if (asientosBoleto[i] == et) return true;
    return false;
}

int leerEntero(const string& mensaje, int minimo, int maximo) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor && valor >= minimo && valor <= maximo) {
            cin.ignore(10000, '\n');
            return valor;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  Entrada no valida. Debe ser un numero entre "
             << minimo << " y " << maximo << ".\n";
    }
}

bool leerSiNo(const string& mensaje) {
    string s;
    while (true) {
        cout << mensaje;
        if (cin >> s) {
            cin.ignore(10000, '\n');
            s = aMayusculas(recortar(s));
            if (s == "S" || s == "SI" || s == "SÍ") return true;
            if (s == "N" || s == "NO") return false;
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
        }
        cout << "  Responda s o n.\n";
    }
}

string leerLinea(const string& mensaje) {
    cout << mensaje;
    string s;
    getline(cin, s);
    return recortar(s);
}

static void crearFilaNormal(int sala, int fila, const string& nombre,
                            int desde, int hasta) {
    nombreFila[sala][fila] = nombre;
    columnasDeFila[sala][fila] = hasta - desde + 1;
    for (int i = desde; i <= hasta; i++) {
        ostringstream ss;
        ss << setw(2) << setfill('0') << i;
        etiqueta[sala][fila][i - desde] = ss.str();
        ocupada[sala][fila][i - desde] = false;
        esDiscapacitado[sala][fila][i - desde] = false;
    }
}

static void crearFilaDiscapacitados(int sala, int fila, int cantidad) {
    nombreFila[sala][fila] = "Fila D";
    columnasDeFila[sala][fila] = cantidad;
    for (int i = 1; i <= cantidad; i++) {
        etiqueta[sala][fila][i - 1] = "D" + to_string(i);
        ocupada[sala][fila][i - 1] = false;
        esDiscapacitado[sala][fila][i - 1] = true;
    }
}

void inicializarSalas() {
    nombreSala[0] = "Sala A";
    pelicula[0] = "Kung Fu Panda 5";
    idioma[0] = "Doblada";
    pantallaArriba[0] = true;
    textoPuerta[0] = "Puerta de entrada: abajo (fondo de la sala)";
    columnaPasillo[0] = -1;
    filasDeSala[0] = 4;
    crearFilaNormal(0, 0, "Fila 1", 1, 4);
    crearFilaNormal(0, 1, "Fila 2", 5, 8);
    crearFilaNormal(0, 2, "Fila 3", 9, 12);
    crearFilaNormal(0, 3, "Fila 4", 13, 16);

    nombreSala[1] = "Sala B";
    pelicula[1] = "Avatar 3";
    idioma[1] = "Subtitulada";
    pantallaArriba[1] = false;
    textoPuerta[1] = "Puerta de entrada: lateral, del lado de la pantalla";
    columnaPasillo[1] = -1;
    filasDeSala[1] = 4;
    crearFilaNormal(1, 0, "Fila 3", 1, 8);
    crearFilaNormal(1, 1, "Fila 2", 9, 16);
    crearFilaNormal(1, 2, "Fila 1", 17, 26);
    crearFilaDiscapacitados(1, 3, 3);

    nombreSala[2] = "Sala C";
    pelicula[2] = "Superman";
    idioma[2] = "Doblada";
    pantallaArriba[2] = true;
    textoPuerta[2] = "Puerta de entrada: abajo (lateral del fondo)";
    columnaPasillo[2] = 3;
    filasDeSala[2] = 5;
    crearFilaDiscapacitados(2, 0, 6);
    crearFilaNormal(2, 1, "Fila 1", 1, 6);
    crearFilaNormal(2, 2, "Fila 2", 7, 12);
    crearFilaNormal(2, 3, "Fila 3", 13, 18);
    crearFilaNormal(2, 4, "Fila 4", 19, 24);
}

int contarLibres(int sala, bool discapacitados) {
    int n = 0;
    for (int f = 0; f < filasDeSala[sala]; f++)
        for (int c = 0; c < columnasDeFila[sala][f]; c++)
            if (!ocupada[sala][f][c] &&
                esDiscapacitado[sala][f][c] == discapacitados)
                n++;
    return n;
}

static int contarOcupados(int sala, bool discapacitados) {
    int n = 0;
    for (int f = 0; f < filasDeSala[sala]; f++)
        for (int c = 0; c < columnasDeFila[sala][f]; c++)
            if (ocupada[sala][f][c] &&
                esDiscapacitado[sala][f][c] == discapacitados)
                n++;
    return n;
}

static bool salaTieneDiscapacitados(int sala) {
    for (int f = 0; f < filasDeSala[sala]; f++)
        for (int c = 0; c < columnasDeFila[sala][f]; c++)
            if (esDiscapacitado[sala][f][c]) return true;
    return false;
}

static void dibujarFila(int sala, int fila,
                        const string asientosBoleto[], int cantidadBoleto) {
    cout << left << setw(8) << (nombreFila[sala][fila] + ":");
    for (int c = 0; c < columnasDeFila[sala][fila]; c++) {
        string et = etiqueta[sala][fila][c];
        string contenido;
        if (ocupada[sala][fila][c] && esDelBoleto(asientosBoleto, cantidadBoleto, et)) {
            contenido = et + "* ";
        } else if (ocupada[sala][fila][c]) {
            contenido = esDiscapacitado[sala][fila][c] ? "DXX" : " XX ";
        } else if (esDiscapacitado[sala][fila][c]) {
            contenido = et + " ";
        } else {
            contenido = " " + et + " ";
        }
        cout << "[" << contenido << "]";
        if (columnaPasillo[sala] > 0 && c == columnaPasillo[sala] - 1)
            cout << "  |  ";
    }
    if (columnasDeFila[sala][fila] > 0 && esDiscapacitado[sala][fila][0])
        cout << "  <- DISCAPACITADOS (Frente a pantalla)";
    cout << "\n";
}

void dibujarMapaConBoleto(int sala, const string asientosBoleto[],
                          int cantidad) {
    const int ANCHO = 60;
    string titulo = "CINE PUEBLO - " + nombreSala[sala];
    int relleno = ANCHO - (int)titulo.size() - 2;
    int izq = relleno / 2;

    cout << "\n"
         << string(izq, '=') << " " << titulo << " "
         << string(relleno - izq, '=') << "\n";

    if (pantallaArriba[sala]) {
        cout << "      [ PANTALLA DE PROYECCION (Arriba) ]\n\n";
        for (int f = 0; f < filasDeSala[sala]; f++)
            dibujarFila(sala, f, asientosBoleto, cantidad);
    } else {
        for (int f = 0; f < filasDeSala[sala]; f++)
            dibujarFila(sala, f, asientosBoleto, cantidad);
        cout << "\n      [ PANTALLA DE PROYECCION (Abajo) ]\n";
    }

    cout << "\n" << textoPuerta[sala] << "\n";
    cout << "Convencion: [ 01 ]=Libre | [ XX ]=Ocupado | [D1 ]=Disc. libre"
         << " | [DXX]=Disc. ocupado | [*]=Boleto consultado\n";
    cout << "Pelicula: " << pelicula[sala] << " (" << idioma[sala] << ")"
         << " | Asientos Libres: "
         << (contarLibres(sala, false) + contarLibres(sala, true))
         << " | Ocupados: "
         << (contarOcupados(sala, false) + contarOcupados(sala, true))
         << "\n";
}

void dibujarMapa(int sala) {
    string vacio[1];
    dibujarMapaConBoleto(sala, vacio, 0);
}

void consultarCartelera() {
    cout << "\n======================= CARTELERA =======================\n";
    cout << "Funciones unicamente a las 8:00 PM (una pelicula por sala)\n\n";
    for (int i = 0; i < NUM_SALAS; i++) {
        int libres = contarLibres(i, false) + contarLibres(i, true);
        cout << (i + 1) << ") " << left << setw(8) << nombreSala[i]
             << " | " << setw(17) << pelicula[i]
             << " | " << setw(11) << idioma[i]
             << " | Disponibles: " << libres << "\n";
    }
}

void consultarSala() {
    cout << "\n---- CONSULTAR SALA ----\n";
    for (int i = 0; i < NUM_SALAS; i++)
        cout << "  " << (i + 1) << ") " << nombreSala[i] << ": "
             << pelicula[i] << "\n";

    int op = leerEntero("Elija la sala: ", 1, NUM_SALAS);
    int s = op - 1;

    cout << "\nPelicula: " << pelicula[s] << " (" << idioma[s] << ")\n";
    cout << "Asientos normales       -> Libres: " << contarLibres(s, false)
         << " | Ocupados: " << contarOcupados(s, false) << "\n";
    if (salaTieneDiscapacitados(s))
        cout << "Asientos discapacitados -> Libres: " << contarLibres(s, true)
             << " | Ocupados: " << contarOcupados(s, true) << "\n";

    dibujarMapa(s);
}

void consultarBoleto() {
    cout << "\n---- CONSULTAR BOLETO VENDIDO ----\n";
    if (numBoletos == 0) {
        cout << "Aun no hay boletos vendidos.\n";
        return;
    }

    string codigo = aMayusculas(leerLinea("Codigo de boleto: "));

    for (int i = 0; i < numBoletos; i++) {
        if (boletoCodigo[i] != codigo) continue;

        int s = boletoSala[i];
        cout << "\nCodigo: " << boletoCodigo[i]
             << " | Pelicula: " << pelicula[s] << " (" << idioma[s] << ")"
             << " | " << nombreSala[s] << "\n";
        cout << "Personas: " << boletoPersonas[i] << " | Total pagado: Lps. "
             << fixed << setprecision(2) << boletoTotal[i] << "\n";

        cout << "*** ESTE BOLETO PERTENECE A LOS ASIENTOS: ";
        for (int j = 0; j < boletoNumAsientos[i]; j++)
            cout << "[" << boletoAsientos[i][j] << "]"
                 << (j + 1 < boletoNumAsientos[i] ? " " : "\n");

        dibujarMapaConBoleto(s, boletoAsientos[i], boletoNumAsientos[i]);
        return;
    }
    cout << "No existe ningun boleto con ese codigo.\n";
}

static bool bloqueValido(int sala, const string elegidos[], int nElegidos,
                         int f, int c) {
    if (nElegidos == 0) return true;
    int f0 = -1, lo = INT_MAX, hi = INT_MIN;
    for (int i = 0; i < nElegidos; i++) {
        int ff, cc;
        if (!obtenerButaca(sala, elegidos[i], ff, cc)) return false;
        f0 = ff;
        lo = min(lo, cc);
        hi = max(hi, cc);
    }
    if (f != f0) return false;
    return (c == lo - 1) || (c == hi + 1);
}

static string generarCodigo() {
    static const char CARACTERES[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
    string codigo;
    for (int i = 0; i < 6; i++)
        codigo += CARACTERES[rand() % 32];
    return codigo;
}

static bool codigoExiste(const string& codigo) {
    for (int i = 0; i < numBoletos; i++)
        if (boletoCodigo[i] == codigo) return true;
    return false;
}

static void liberarAsientos(int sala, const string elegidos[], int nElegidos) {
    for (int i = 0; i < nElegidos; i++) {
        int f, c;
        if (obtenerButaca(sala, elegidos[i], f, c))
            ocupada[sala][f][c] = false;
    }
}

void venderBoleto() {
    cout << "\n---- VENDER BOLETO ----\n";
    cout << "Precios: Normal Lps. " << PRECIO_NORMAL
         << " | Dorado Lps. " << PRECIO_DORADO << "\n";
    cout << "Descuento del 20% para tercera edad (mas de 60 anos)\n\n";

    int n = leerEntero("Cantidad de personas: ", 1, MAX_PERSONAS);

    bool disc[MAX_PERSONAS];
    int nDisc = 0;
    double total = 0;

    for (int i = 0; i < n; i++) {
        cout << "\nPersona " << (i + 1) << " de " << n << ":\n";
        int edad = leerEntero("  Edad: ", 0, 120);
        disc[i] = leerSiNo("  ¿Usara asiento para discapacitados? (s/n): ");
        if (disc[i]) nDisc++;
        bool dorado = leerSiNo("  ¿Boleto dorado (Lps. 100.00)? (s/n): ");

        double precio = dorado ? PRECIO_DORADO : PRECIO_NORMAL;
        if (edad > EDAD_TERCERA_EDAD)
            precio = precio * (1.0 - DESCUENTO_TERCERA_EDAD);
        total += precio;
    }

    int nNormales = n - nDisc;

    int candidatas[NUM_SALAS];
    int numCandidatas = 0;
    cout << "\nPeliculas con espacio para " << n << " persona(s):\n";
    for (int i = 0; i < NUM_SALAS; i++) {
        if (contarLibres(i, false) >= nNormales &&
            contarLibres(i, true) >= nDisc) {
            candidatas[numCandidatas++] = i;
            cout << "  " << numCandidatas << ") " << left << setw(8)
                 << nombreSala[i] << " | " << setw(17) << pelicula[i] << " | "
                 << idioma[i] << " | Libres: "
                 << (contarLibres(i, false) + contarLibres(i, true)) << "\n";
        }
    }
    if (numCandidatas == 0) {
        cout << "\nLo sentimos, no hay ninguna sala con suficientes asientos.\n";
        return;
    }

    int op = leerEntero("Elija la pelicula: ", 1, numCandidatas);
    int sala = candidatas[op - 1];

    cout << "\nElija los asientos. Deben estar juntos, en la misma fila,\n";
    cout << "sin dejar sillas vacias entre dos asientos elegidos.\n";
    cout << "Formato: asiento normal (ej. 05) o discapacitado (ej. D1)\n";
    dibujarMapa(sala);

    string elegidos[MAX_PERSONAS];
    int nElegidos = 0;
    for (int i = 0; i < n; i++) {
        while (true) {
            string et = aMayusculas(
                leerLinea("  Asiento para la persona " + to_string(i + 1) + ": "));
            if (et.size() == 1 && isdigit((unsigned char)et[0]))
                et = "0" + et;

            int f, c;
            if (!obtenerButaca(sala, et, f, c)) {
                cout << "  El asiento \"" << et << "\" no existe. Intente de nuevo.\n";
                continue;
            }
            if (ocupada[sala][f][c]) {
                cout << "  El asiento " << et << " ya esta ocupado. Intente de nuevo.\n";
                continue;
            }
            if (esDiscapacitado[sala][f][c] != disc[i]) {
                if (esDiscapacitado[sala][f][c])
                    cout << "  Ese asiento es para discapacitados y esta persona no lo necesita.\n";
                else
                    cout << "  Esta persona necesita un asiento de la fila D (discapacitados).\n";
                continue;
            }
            if (!bloqueValido(sala, elegidos, nElegidos, f, c)) {
                cout << "  No se puede dejar una silla vacia entre dos asientos:\n";
                cout << "  los asientos deben ser consecutivos en la misma fila.\n";
                continue;
            }
            ocupada[sala][f][c] = true;
            elegidos[nElegidos++] = et;
            break;
        }
        dibujarMapaConBoleto(sala, elegidos, nElegidos);
    }

    cout << "\nResumen de la compra:\n";
    cout << "  Sala: " << nombreSala[sala] << " | Pelicula: " << pelicula[sala]
         << " (" << idioma[sala] << ")\n  Asientos: ";
    for (int i = 0; i < nElegidos; i++)
        cout << elegidos[i] << (i + 1 < nElegidos ? ", " : "\n");
    cout << fixed << setprecision(2);
    cout << "  Total: Lps. " << total << "\n";

    if (!leerSiNo("¿Confirmar la compra? (s/n): ")) {
        liberarAsientos(sala, elegidos, nElegidos);
        cout << "\nCompra cancelada. Los asientos quedaron libres.\n";
        return;
    }

    if (numBoletos >= MAX_BOLETOS) {
        cout << "\nError: se alcanzo el limite de boletos almacenados.\n";
        liberarAsientos(sala, elegidos, nElegidos);
        return;
    }

    string codigo;
    do {
        codigo = generarCodigo();
    } while (codigoExiste(codigo));

    boletoCodigo[numBoletos] = codigo;
    boletoSala[numBoletos] = sala;
    boletoPersonas[numBoletos] = n;
    boletoNumAsientos[numBoletos] = nElegidos;
    boletoTotal[numBoletos] = total;
    for (int i = 0; i < nElegidos; i++)
        boletoAsientos[numBoletos][i] = elegidos[i];
    numBoletos++;

    cout << "\n¡Compra realizada con exito!\n";
    cout << "  Codigo de boleto: " << codigo << "\n";
    cout << "  Total pagado: Lps. " << total << "\n";
}
