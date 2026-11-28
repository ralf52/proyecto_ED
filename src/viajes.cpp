#include "viajes.h"

#include <iomanip>
#include <iostream>

// ---------- Viaje ----------
Viaje::Viaje()
{
    codigo = 0;
    distancia = 0;
    tarifa = 0;
}

Viaje::Viaje(int codigo, string pasajero, string origen, string destino,
             string conductor, float distancia, float tarifa)
{
    this->codigo = codigo;
    this->pasajero = pasajero;
    this->origen = origen;
    this->destino = destino;
    this->conductor = conductor;
    this->distancia = distancia;
    this->tarifa = tarifa;
}

int Viaje::getCodigo() const { return codigo; }
string Viaje::getPasajero() const { return pasajero; }
string Viaje::getOrigen() const { return origen; }
string Viaje::getDestino() const { return destino; }
string Viaje::getConductor() const { return conductor; }
float Viaje::getDistancia() const { return distancia; }
float Viaje::getTarifa() const { return tarifa; }

void Viaje::mostrar() const
{
    cout << "#" << codigo << " | " << pasajero << " | " << origen << " -> "
         << destino << " | Conductor: " << conductor << " | " << distancia
         << " km | $";
    streamsize anterior = cout.precision(2); // guardar y restaurar el formato
    cout << fixed << tarifa << resetiosflags(ios::fixed) << endl;
    cout.precision(anterior);
}

NodoViaje::NodoViaje(Viaje viaje)
{
    dato = viaje;
    sig = NULL;
    ant = NULL;
}

// ---------- Cola ----------
Cola::Cola()
{
    inicio = NULL;
    fin = NULL;
}

Cola::~Cola()
{
    while (inicio != NULL)
    {
        NodoViaje *aux = inicio;
        inicio = inicio->sig;
        delete aux;
    }
}

bool Cola::vacia() const { return inicio == NULL; }

void Cola::encolar(Viaje viaje)
{
    NodoViaje *nuevo = new NodoViaje(viaje);
    if (inicio == NULL)
        inicio = nuevo;
    else
        fin->sig = nuevo;
    fin = nuevo;
}

Viaje Cola::desencolar()
{
    Viaje viaje;
    if (inicio != NULL)
    {
        NodoViaje *aux = inicio;
        viaje = inicio->dato;
        inicio = inicio->sig;
        if (inicio == NULL)
            fin = NULL;
        delete aux;
    }
    return viaje;
}

void Cola::mostrar() const
{
    if (inicio == NULL)
        cout << "No hay solicitudes pendientes.\n";
    else
    {
        NodoViaje *aux = inicio;
        while (aux != NULL)
        {
            aux->dato.mostrar();
            aux = aux->sig;
        }
    }
}

// ---------- Pila ----------
Pila::Pila() { tope = NULL; }

Pila::~Pila()
{
    while (tope != NULL)
    {
        NodoViaje *aux = tope;
        tope = tope->sig;
        delete aux;
    }
}

bool Pila::vacia() const { return tope == NULL; }

void Pila::push(Viaje viaje)
{
    NodoViaje *nuevo = new NodoViaje(viaje);
    nuevo->sig = tope;
    tope = nuevo;
}

Viaje Pila::pop()
{
    Viaje viaje;
    if (tope != NULL)
    {
        NodoViaje *aux = tope;
        viaje = tope->dato;
        tope = tope->sig;
        delete aux;
    }
    return viaje;
}

void Pila::mostrar() const
{
    if (tope == NULL)
        cout << "El historial esta vacio.\n";
    else
    {
        NodoViaje *aux = tope;
        while (aux != NULL)
        {
            aux->dato.mostrar();
            aux = aux->sig;
        }
    }
}

// ---------- LDoble (lineal, sin encabezado) ----------
LDoble::LDoble() { inicio = NULL; }

LDoble::~LDoble()
{
    while (inicio != NULL)
    {
        NodoViaje *aux = inicio;
        inicio = inicio->sig;
        delete aux;
    }
}

void LDoble::agregar(Viaje viaje)
{
    NodoViaje *nuevo = new NodoViaje(viaje);
    if (inicio == NULL)
        inicio = nuevo;
    else
    {
        NodoViaje *ultimo = inicio;
        while (ultimo->sig != NULL)
            ultimo = ultimo->sig;
        ultimo->sig = nuevo;
        nuevo->ant = ultimo;
    }
}

void LDoble::eliminarFinal()
{
    if (inicio != NULL)
    {
        NodoViaje *ultimo = inicio;
        while (ultimo->sig != NULL)
            ultimo = ultimo->sig;
        if (ultimo->ant == NULL)
            inicio = NULL;
        else
            ultimo->ant->sig = NULL;
        delete ultimo;
    }
}

void LDoble::mostrarAdelante() const
{
    if (inicio == NULL)
        cout << "No hay viajes en la lista doble.\n";
    else
    {
        NodoViaje *aux = inicio;
        while (aux != NULL)
        {
            aux->dato.mostrar();
            aux = aux->sig;
        }
    }
}

void LDoble::mostrarAtras() const
{
    if (inicio == NULL)
        cout << "No hay viajes en la lista doble.\n";
    else
    {
        NodoViaje *aux = inicio;
        while (aux->sig != NULL)
            aux = aux->sig;
        while (aux != NULL)
        {
            aux->dato.mostrar();
            aux = aux->ant;
        }
    }
}

// ---------- LDobleEnc (lineal, con encabezado) ----------
LDobleEnc::LDobleEnc()
{
    inicio = NULL;
    final = NULL;
}

LDobleEnc::~LDobleEnc()
{
    while (inicio != NULL)
    {
        NodoViaje *aux = inicio;
        inicio = inicio->sig;
        delete aux;
    }
}

void LDobleEnc::agregar(Viaje viaje)
{
    NodoViaje *nuevo = new NodoViaje(viaje);
    if (inicio == NULL)
        inicio = nuevo;
    else
    {
        final->sig = nuevo;
        nuevo->ant = final;
    }
    final = nuevo;
}

// Quita el viaje con ese codigo y lo regresa por referencia.
bool LDobleEnc::eliminarCodigo(int codigo, Viaje &viaje)
{
    NodoViaje *aux = inicio;
    while (aux != NULL && aux->dato.getCodigo() != codigo)
        aux = aux->sig;
    if (aux == NULL)
        return false;

    viaje = aux->dato;
    if (aux == inicio)
        inicio = aux->sig;
    else
        aux->ant->sig = aux->sig;
    if (aux == final)
        final = aux->ant;
    else
        aux->sig->ant = aux->ant;
    delete aux;
    return true;
}

void LDobleEnc::mostrar() const
{
    if (inicio == NULL)
        cout << "No hay viajes activos.\n";
    else
    {
        NodoViaje *aux = inicio;
        while (aux != NULL)
        {
            aux->dato.mostrar();
            aux = aux->sig;
        }
    }
}

// ---------- LSimple (lineal, sin encabezado) ----------
LSimple::LSimple() { inicio = NULL; }

LSimple::~LSimple()
{
    while (inicio != NULL)
    {
        NodoViaje *aux = inicio;
        inicio = inicio->sig;
        delete aux;
    }
}

void LSimple::agregar(Viaje viaje)
{
    NodoViaje *nuevo = new NodoViaje(viaje);
    if (inicio == NULL)
        inicio = nuevo;
    else
    {
        NodoViaje *ultimo = inicio;
        while (ultimo->sig != NULL)
            ultimo = ultimo->sig;
        ultimo->sig = nuevo;
    }
}

void LSimple::mostrar() const
{
    if (inicio == NULL)
        cout << "No hay viajes del dia.\n";
    else
    {
        NodoViaje *aux = inicio;
        while (aux != NULL)
        {
            aux->dato.mostrar();
            aux = aux->sig;
        }
    }
}
