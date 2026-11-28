#pragma once
#include <iomanip>
#include <iostream>
#include <string>
#include "nodo.h"

using namespace std;

const int MAX_CONDUCTORES = 100;

// Registro de datos del conductor.
class Conductor
{
    int codigo;
    string proveedor;
    string nombre;
    float calificacion;
    float tarifaBase;
    bool disponible;

  public:
    Conductor()
    {
        codigo = 0;
        calificacion = 0;
        tarifaBase = 0;
        disponible = true;
    }
    Conductor(int c, string p, string n, float cal, float tarifa)
    {
        codigo = c;
        proveedor = p;
        nombre = n;
        calificacion = cal;
        tarifaBase = tarifa;
        disponible = true;
    }
    int getCodigo() { return codigo; }
    string getProveedor() { return proveedor; }
    string getNombre() { return nombre; }
    float getCalificacion() { return calificacion; }
    float getTarifaBase() { return tarifaBase; }
    bool estaDisponible() { return disponible; }
    void setDisponible(bool valor) { disponible = valor; }

    void mostrarDatos()
    {
        cout << left << setw(6) << codigo << setw(16) << proveedor << setw(22)
             << nombre << setw(8) << calificacion << setw(10) << tarifaBase
             << (disponible ? "Disponible" : "Ocupado") << endl;
    }
};

class NodoConductor
{
  public:
    Conductor dato;
    NodoConductor *sig;
    NodoConductor *ant;
    NodoConductor(Conductor c)
    {
        dato = c;
        sig = NULL;
        ant = NULL;
    }
};

// Lista Doble Circular con Encabezado (inicio y final): conductores registrados.
class LDCircularEnc
{
    NodoConductor *inicio;
    NodoConductor *final;

  public:
    LDCircularEnc()
    {
        inicio = NULL;
        final = NULL;
    }
    ~LDCircularEnc()
    {
        if (inicio != NULL)
        {
            NodoConductor *actual = inicio->sig;
            while (actual != inicio)
            {
                NodoConductor *aux = actual;
                actual = actual->sig;
                delete aux;
            }
            delete inicio;
        }
    }

    void agregar(Conductor c)
    {
        NodoConductor *nuevo = new NodoConductor(c);
        if (inicio == NULL)
        {
            nuevo->sig = nuevo;
            nuevo->ant = nuevo;
            inicio = nuevo;
        }
        else
        {
            nuevo->sig = inicio;
            nuevo->ant = final;
            final->sig = nuevo;
            inicio->ant = nuevo;
        }
        final = nuevo;
    }

    void mostrar()
    {
        if (inicio == NULL)
            cout << "No hay conductores registrados.\n";
        else
        {
            cout << left << setw(6) << "ID" << setw(16) << "Proveedor"
                 << setw(22) << "Nombre" << setw(8) << "Calif." << setw(10)
                 << "Base" << "Estado\n";
            NodoConductor *aux = inicio;
            do
            {
                aux->dato.mostrarDatos();
                aux = aux->sig;
            } while (aux != inicio);
        }
    }

    // Busqueda lineal por nombre. Regresa NULL si no existe.
    Conductor *buscarLineal(string nombre)
    {
        Conductor *encontrado = NULL;
        if (inicio != NULL)
        {
            NodoConductor *aux = inicio;
            do
            {
                if (aux->dato.getNombre() == nombre)
                    encontrado = &aux->dato;
                aux = aux->sig;
            } while (aux != inicio && encontrado == NULL);
        }
        return encontrado;
    }

    // Busqueda lineal por codigo. Regresa NULL si no existe.
    Conductor *buscarCodigo(int codigo)
    {
        Conductor *encontrado = NULL;
        if (inicio != NULL)
        {
            NodoConductor *aux = inicio;
            do
            {
                if (aux->dato.getCodigo() == codigo)
                    encontrado = &aux->dato;
                aux = aux->sig;
            } while (aux != inicio && encontrado == NULL);
        }
        return encontrado;
    }

    // Copia la lista a un arreglo (para ordenar y buscar en binario).
    void copiarA(Conductor arreglo[], int &total)
    {
        total = 0;
        if (inicio != NULL)
        {
            NodoConductor *aux = inicio;
            do
            {
                arreglo[total] = aux->dato;
                total++;
                aux = aux->sig;
            } while (aux != inicio && total < MAX_CONDUCTORES);
        }
    }

    int getCantidad()
    {
        int total = 0;
        if (inicio != NULL)
        {
            NodoConductor *aux = inicio;
            do
            {
                total++;
                aux = aux->sig;
            } while (aux != inicio);
        }
        return total;
    }
};

// Lista Simple Circular sin Encabezado (solo inicio): rotacion de conductores.
// Guarda el codigo del conductor; el estado se consulta en LDCircularEnc.
class LSCircularSE
{
    Nodo *inicio;

  public:
    LSCircularSE() { inicio = NULL; }
    ~LSCircularSE()
    {
        if (inicio != NULL)
        {
            Nodo *actual = inicio->sig;
            while (actual != inicio)
            {
                Nodo *aux = actual;
                actual = actual->sig;
                delete aux;
            }
            delete inicio;
        }
    }

    void agregarFinal(int codigo)
    {
        Nodo *nuevo = new Nodo(codigo);
        if (inicio == NULL)
        {
            nuevo->sig = nuevo;
            inicio = nuevo;
        }
        else
        {
            Nodo *ultimo = inicio;
            while (ultimo->sig != inicio)
                ultimo = ultimo->sig;
            ultimo->sig = nuevo;
            nuevo->sig = inicio;
        }
    }

    int contar()
    {
        int total = 0;
        if (inicio != NULL)
        {
            Nodo *aux = inicio;
            do
            {
                total++;
                aux = aux->sig;
            } while (aux != inicio);
        }
        return total;
    }

    // Codigo del conductor al que le toca el turno.
    int getActual() { return inicio->getValor(); }

    // Pasa el turno al siguiente conductor.
    void rotar()
    {
        if (inicio != NULL)
            inicio = inicio->sig;
    }

    void mostrar(LDCircularEnc &conductores)
    {
        if (inicio == NULL)
            cout << "No hay conductores para rotar.\n";
        else
        {
            int turno = 1;
            Nodo *aux = inicio;
            do
            {
                Conductor *c = conductores.buscarCodigo(aux->getValor());
                cout << "Turno " << turno << ": " << c->getNombre() << " ("
                     << (c->estaDisponible() ? "Disponible" : "Ocupado")
                     << ")" << endl;
                turno++;
                aux = aux->sig;
            } while (aux != inicio);
        }
    }
};
