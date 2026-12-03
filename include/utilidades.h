#pragma once
#include <string>
#include "conductor.h"
#include "viajes.h"

using namespace std;

int leerEntero(string mensaje);
float leerReal(string mensaje);
string leerTexto(string mensaje);
void cargarConfig(float &tarifaKm);
void guardarLog(string evento);
bool cargarCatalogoCD(LDCircularEnc &conductores);
bool guardarCatalogoCD(LDCircularEnc &conductores);
void leerCatalogoCD();
void ordenarBurbuja(Conductor arreglo[], int total, bool porCalificacion);
int buscarBinaria(Conductor arreglo[], int total, int codigo);
void mostrarViajes(Cola &solicitudes, LSimple &viajesDelDia,
                   LDobleEnc &viajesActivos, Pila &historial, LDoble &lista);
