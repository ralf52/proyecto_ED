#pragma once
#include <string>
#include "nodo.h"

using namespace std;

const int MAX_ZONAS = 5;
const int INF = 999; // sin ruta directa en la matriz

// ---------- Lista Simple Circular con Encabezado (inicio y final): catalogo ----------
class NodoZona
{
  public:
    string nombre;
    NodoZona *sig;
    NodoZona(string n);
};

class LSCircularEnc
{
    NodoZona *inicio;
    NodoZona *final;

  public:
    LSCircularEnc();
    ~LSCircularEnc();
    void agregarFinal(string zona);
    void mostrar();
};

// ---------- Cola y pilas auxiliares para los recorridos del grafo ----------
class ColaInt
{
    Nodo *inicio;
    Nodo *final;

  public:
    ColaInt();
    ~ColaInt();
    bool vacia();
    void encolar(int v);
    int desencolar();
};

class PilaInt
{
    Nodo *tope;

  public:
    PilaInt();
    ~PilaInt();
    bool vacia();
    void push(int v);
    int pop();
};

// Pila de parejas (origen, destino) para desplegar la ruta.
class NodoPar
{
  public:
    int origen;
    int destino;
    NodoPar *sig;
    NodoPar(int o, int d);
};

class PilaPar
{
    NodoPar *tope;

  public:
    PilaPar();
    ~PilaPar();
    bool vacia();
    void push(int o, int d);
    void pop();
    int getOrigen();
    int getDestino();
};

// ---------- Grafo: matriz de adyacencia + lista de adyacencia ----------
class NodoArista
{
  public:
    int destino;
    int costo;
    NodoArista *sig;
    NodoArista(int d, int c);
};

class Grafo
{
    string zonas[MAX_ZONAS];
    float tarifaZona[MAX_ZONAS];          // arreglo de tarifas base por zona
    int matriz[MAX_ZONAS][MAX_ZONAS];     // matriz de adyacencia (distancias)
    NodoArista *adyacencia[MAX_ZONAS];    // lista de adyacencia
    void agregarRuta(int a, int b, int costo);
    void desplegarRuta(PilaPar &pila, int destino);

  public:
    Grafo();
    ~Grafo();
    string getNombre(int i);
    float getTarifaZona(int i);
    int rutaMejor(int origen, int destino, bool mostrar);
    void recorridoAnchura(int origen);
    void recorridoProfundidad(int origen);
    void mostrarZonas();
    void mostrarMatriz();
    void mostrarLista();
};

// ---------- Arbol binario de busqueda de zonas ----------
class NodoArbol
{
  public:
    string nombre;
    NodoArbol *izq;
    NodoArbol *der;
    NodoArbol(string n);
};

class Arbol
{
    NodoArbol *raiz;
    void insertar(NodoArbol *&nodo, string nombre);
    void mostrar(NodoArbol *nodo, int nivel);
    void recorrePreorder(NodoArbol *nodo);
    void recorreInorder(NodoArbol *nodo);
    void recorrePostorder(NodoArbol *nodo);
    void destruir(NodoArbol *nodo);

  public:
    Arbol();
    ~Arbol();
    void insertar(string nombre);
    void mostrar();
    void recorrePreorder();
    void recorreInorder();
    void recorrePostorder();
};
