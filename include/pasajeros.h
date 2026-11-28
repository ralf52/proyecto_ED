#pragma once
#include <iostream>
#include <string>

using namespace std;

// Registro de datos del pasajero.
class DatosPasajeros
{
    int codigo;
    string nombre;
    string telefono;

  public:
    DatosPasajeros() { codigo = 0; }
    DatosPasajeros(int c, string n, string t)
    {
        codigo = c;
        nombre = n;
        telefono = t;
    }
    int getCodigo() { return codigo; }
    string getNombre() { return nombre; }
    void mostrar()
    {
        cout << codigo << " - " << nombre << " - " << telefono << endl;
    }
};

class NodoPasajero
{
  public:
    DatosPasajeros dato;
    NodoPasajero *sig;
    NodoPasajero(DatosPasajeros p)
    {
        dato = p;
        sig = NULL;
    }
};

// Lista Simple Lineal con Encabezado (inicio y final): pasajeros registrados.
class LSimpleEnc
{
    NodoPasajero *inicio;
    NodoPasajero *final;

  public:
    LSimpleEnc()
    {
        inicio = NULL;
        final = NULL;
    }
    ~LSimpleEnc()
    {
        while (inicio != NULL)
        {
            NodoPasajero *aux = inicio;
            inicio = inicio->sig;
            delete aux;
        }
    }

    void agregar(DatosPasajeros pasajero)
    {
        NodoPasajero *nuevo = new NodoPasajero(pasajero);
        if (inicio == NULL)
            inicio = nuevo;
        else
            final->sig = nuevo;
        final = nuevo;
    }

    // Busqueda lineal por codigo. Regresa NULL si no existe.
    DatosPasajeros *buscar(int codigo)
    {
        NodoPasajero *aux = inicio;
        while (aux != NULL && aux->dato.getCodigo() != codigo)
            aux = aux->sig;
        if (aux == NULL)
            return NULL;
        return &aux->dato;
    }

    void mostrar()
    {
        if (inicio == NULL)
            cout << "No hay pasajeros registrados.\n";
        else
        {
            NodoPasajero *aux = inicio;
            while (aux != NULL)
            {
                aux->dato.mostrar();
                aux = aux->sig;
            }
        }
    }
};
