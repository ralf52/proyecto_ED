#pragma once
#include <string>

using namespace std;

class Viaje
{
    int codigo;
    string pasajero;
    string origen;
    string destino;
    string conductor;
    float distancia;
    float tarifa;

  public:
    Viaje();
    Viaje(int codigo, string pasajero, string origen, string destino,
          string conductor, float distancia, float tarifa);
    int getCodigo() const;
    string getPasajero() const;
    string getOrigen() const;
    string getDestino() const;
    string getConductor() const;
    float getDistancia() const;
    float getTarifa() const;
    void mostrar() const;
};

// Nodo doble: lo usan Cola, Pila, LDoble, LDobleEnc y LSimple.
class NodoViaje
{
  public:
    Viaje dato;
    NodoViaje *sig;
    NodoViaje *ant;
    NodoViaje(Viaje viaje);
};

// Cola FIFO: solicitudes pendientes.
class Cola
{
    NodoViaje *inicio;
    NodoViaje *fin;

  public:
    Cola();
    ~Cola();
    bool vacia() const;
    void encolar(Viaje viaje);
    Viaje desencolar();
    void mostrar() const;
};

// Pila LIFO: historial y deshacer.
class Pila
{
    NodoViaje *tope;

  public:
    Pila();
    ~Pila();
    bool vacia() const;
    void push(Viaje viaje);
    Viaje pop();
    void mostrar() const;
};

// Lista Doble Lineal sin Encabezado (solo inicio): historial navegable.
class LDoble
{
    NodoViaje *inicio;

  public:
    LDoble();
    ~LDoble();
    void agregar(Viaje viaje);
    void eliminarFinal();
    void mostrarAdelante() const;
    void mostrarAtras() const;
};

// Lista Doble Lineal con Encabezado (inicio y final): viajes activos.
class LDobleEnc
{
    NodoViaje *inicio;
    NodoViaje *final;

  public:
    LDobleEnc();
    ~LDobleEnc();
    void agregar(Viaje viaje);
    bool eliminarCodigo(int codigo, Viaje &viaje);
    void mostrar() const;
};

// Lista Simple Lineal sin Encabezado (solo inicio): viajes del dia.
class LSimple
{
    NodoViaje *inicio;

  public:
    LSimple();
    ~LSimple();
    void agregar(Viaje viaje);
    void mostrar() const;
};
