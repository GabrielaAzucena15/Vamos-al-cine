#ifndef CINE_H
#define CINE_H

#include <string>

const double PRECIO_NORMAL = 80.0;
const double PRECIO_DORADO = 100.0;
const double DESCUENTO_TERCERA_EDAD = 0.20;
const int EDAD_TERCERA_EDAD = 60;

const int NUM_SALAS = 3;
const int MAX_FILAS = 5;
const int MAX_COLUMNAS = 8;
const int MAX_PERSONAS = 40;
const int MAX_BOLETOS = 200;

void inicializarSalas();

void dibujarMapa(int sala);

void dibujarMapaConBoleto(int sala, const std::string asientosBoleto[],
                          int cantidad);

int contarLibres(int sala, bool discapacitados);

void consultarCartelera();
void consultarSala();
void consultarBoleto();
void venderBoleto();

int leerEntero(const std::string& mensaje, int minimo, int maximo);
bool leerSiNo(const std::string& mensaje);
std::string leerLinea(const std::string& mensaje);

#endif
