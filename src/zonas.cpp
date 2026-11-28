#include "zonas.h"

#include <iomanip>
#include <iostream>

// ---------- LSCircularEnc ----------
NodoZona::NodoZona(string n)
{
    nombre = n;
    sig = NULL;
}

LSCircularEnc::LSCircularEnc()
{
    inicio = NULL;
    final = NULL;
}

LSCircularEnc::~LSCircularEnc()
{
    if (inicio != NULL)
    {
        NodoZona *actual = inicio->sig;
        while (actual != inicio)
        {
            NodoZona *aux = actual;
            actual = actual->sig;
            delete aux;
        }
        delete inicio;
    }
}

void LSCircularEnc::agregarFinal(string zona)
{
    NodoZona *nuevo = new NodoZona(zona);
    if (inicio == NULL)
        inicio = nuevo;
    else
        final->sig = nuevo;
    nuevo->sig = inicio;
    final = nuevo;
}

void LSCircularEnc::mostrar()
{
    if (inicio == NULL)
        cout << "Catalogo vacio." << endl;
    else
    {
        NodoZona *aux = inicio;
        do
        {
            cout << "[" << aux->nombre << "] ";
            aux = aux->sig;
        } while (aux != inicio);
        cout << endl;
    }
}

// ---------- ColaInt ----------
ColaInt::ColaInt()
{
    inicio = NULL;
    final = NULL;
}

ColaInt::~ColaInt()
{
    while (inicio != NULL)
    {
        Nodo *aux = inicio;
        inicio = inicio->sig;
        delete aux;
    }
}

bool ColaInt::vacia() { return inicio == NULL; }

void ColaInt::encolar(int v)
{
    Nodo *nuevo = new Nodo(v);
    if (inicio == NULL)
        inicio = nuevo;
    else
        final->sig = nuevo;
    final = nuevo;
}

int ColaInt::desencolar()
{
    int valor = -1;
    if (inicio != NULL)
    {
        Nodo *aux = inicio;
        valor = inicio->getValor();
        inicio = inicio->sig;
        if (inicio == NULL)
            final = NULL;
        delete aux;
    }
    return valor;
}

// ---------- PilaInt ----------
PilaInt::PilaInt() { tope = NULL; }

PilaInt::~PilaInt()
{
    while (tope != NULL)
    {
        Nodo *aux = tope;
        tope = tope->sig;
        delete aux;
    }
}

bool PilaInt::vacia() { return tope == NULL; }

void PilaInt::push(int v)
{
    Nodo *nuevo = new Nodo(v);
    nuevo->sig = tope;
    tope = nuevo;
}

int PilaInt::pop()
{
    int valor = -1;
    if (tope != NULL)
    {
        Nodo *aux = tope;
        valor = tope->getValor();
        tope = tope->sig;
        delete aux;
    }
    return valor;
}

// ---------- PilaPar ----------
NodoPar::NodoPar(int o, int d)
{
    origen = o;
    destino = d;
    sig = NULL;
}

PilaPar::PilaPar() { tope = NULL; }

PilaPar::~PilaPar()
{
    while (tope != NULL)
        pop();
}

bool PilaPar::vacia() { return tope == NULL; }

void PilaPar::push(int o, int d)
{
    NodoPar *nuevo = new NodoPar(o, d);
    nuevo->sig = tope;
    tope = nuevo;
}

void PilaPar::pop()
{
    if (tope != NULL)
    {
        NodoPar *aux = tope;
        tope = tope->sig;
        delete aux;
    }
}

int PilaPar::getOrigen() { return tope->origen; }
int PilaPar::getDestino() { return tope->destino; }

// ---------- Grafo ----------
NodoArista::NodoArista(int d, int c)
{
    destino = d;
    costo = c;
    sig = NULL;
}

Grafo::Grafo()
{
    zonas[0] = "Centro";
    zonas[1] = "Americana";
    zonas[2] = "Oblatos";
    zonas[3] = "Tlaquepaque";
    zonas[4] = "Zapopan";

    tarifaZona[0] = 10;
    tarifaZona[1] = 12;
    tarifaZona[2] = 8;
    tarifaZona[3] = 10;
    tarifaZona[4] = 15;

    for (int i = 0; i < MAX_ZONAS; i++)
    {
        adyacencia[i] = NULL;
        for (int j = 0; j < MAX_ZONAS; j++)
            matriz[i][j] = (i == j) ? 0 : INF;
    }

    // Rutas directas (llenan la matriz y la lista de adyacencia)
    agregarRuta(0, 1, 4); // Centro - Americana
    agregarRuta(0, 2, 5); // Centro - Oblatos
    agregarRuta(1, 3, 6); // Americana - Tlaquepaque
    agregarRuta(1, 4, 3); // Americana - Zapopan
    agregarRuta(2, 3, 4); // Oblatos - Tlaquepaque
    agregarRuta(3, 4, 5); // Tlaquepaque - Zapopan
}

Grafo::~Grafo()
{
    for (int i = 0; i < MAX_ZONAS; i++)
        while (adyacencia[i] != NULL)
        {
            NodoArista *aux = adyacencia[i];
            adyacencia[i] = adyacencia[i]->sig;
            delete aux;
        }
}

void Grafo::agregarRuta(int a, int b, int costo)
{
    matriz[a][b] = costo;
    matriz[b][a] = costo;

    NodoArista *nuevoA = new NodoArista(b, costo);
    nuevoA->sig = adyacencia[a];
    adyacencia[a] = nuevoA;

    NodoArista *nuevoB = new NodoArista(a, costo);
    nuevoB->sig = adyacencia[b];
    adyacencia[b] = nuevoB;
}

string Grafo::getNombre(int i) { return zonas[i]; }
float Grafo::getTarifaZona(int i) { return tarifaZona[i]; }

// Ruta "primero el mejor" (menor costo). Regresa el costo total o -1 si no hay ruta.
int Grafo::rutaMejor(int origen, int destino, bool mostrar)
{
    int costo[MAX_ZONAS];
    bool enCostos[MAX_ZONAS];   // esta en la lista de costos
    bool enOrdenada[MAX_ZONAS]; // esta en la lista ordenada (pendiente)
    PilaPar pila;
    int resultado = -1;
    bool terminado = false;

    for (int i = 0; i < MAX_ZONAS; i++)
    {
        costo[i] = 0;
        enCostos[i] = false;
        enOrdenada[i] = false;
    }
    enCostos[origen] = true;
    enOrdenada[origen] = true;

    while (!terminado)
    {
        // primer vertice de la lista ordenada = el de menor costo
        int actual = -1;
        for (int i = 0; i < MAX_ZONAS; i++)
            if (enOrdenada[i] && (actual == -1 || costo[i] < costo[actual]))
                actual = i;

        if (actual == -1) // la lista ordenada se vacio: no hay ruta
            terminado = true;
        else
        {
            enOrdenada[actual] = false;
            if (actual == destino)
            {
                resultado = costo[actual];
                terminado = true;
                if (mostrar)
                    desplegarRuta(pila, destino);
            }
            else
            {
                NodoArista *a = adyacencia[actual];
                while (a != NULL)
                {
                    int nuevo = costo[actual] + a->costo;
                    if (!enCostos[a->destino])
                    {
                        enCostos[a->destino] = true;
                        costo[a->destino] = nuevo;
                        enOrdenada[a->destino] = true;
                        pila.push(actual, a->destino);
                    }
                    else if (nuevo < costo[a->destino])
                    {
                        costo[a->destino] = nuevo;
                        enOrdenada[a->destino] = true;
                        pila.push(actual, a->destino);
                    }
                    a = a->sig;
                }
            }
        }
    }
    return resultado;
}

// Desplegar la ruta (pseudocodigo de clase): imprime de destino a origen.
void Grafo::desplegarRuta(PilaPar &pila, int destino)
{
    int actual = destino;
    bool primero = true;
    cout << "Ruta (destino a origen): ";
    while (!pila.vacia())
    {
        if (!primero)
            cout << " <- ";
        cout << zonas[actual];
        primero = false;
        while (!pila.vacia() && pila.getDestino() != actual)
            pila.pop();
        if (!pila.vacia())
            actual = pila.getOrigen();
    }
    cout << endl;
}

// Recorrido en anchura con una cola.
void Grafo::recorridoAnchura(int origen)
{
    ColaInt cola;
    bool visitado[MAX_ZONAS];
    for (int i = 0; i < MAX_ZONAS; i++)
        visitado[i] = false;

    cola.encolar(origen);
    while (!cola.vacia())
    {
        int actual = cola.desencolar();
        if (!visitado[actual])
        {
            cout << zonas[actual] << " ";
            visitado[actual] = true;
            NodoArista *a = adyacencia[actual];
            while (a != NULL)
            {
                if (!visitado[a->destino])
                    cola.encolar(a->destino);
                a = a->sig;
            }
        }
    }
    cout << endl;
}

// Recorrido en profundidad con una pila.
void Grafo::recorridoProfundidad(int origen)
{
    PilaInt pila;
    bool visitado[MAX_ZONAS];
    for (int i = 0; i < MAX_ZONAS; i++)
        visitado[i] = false;

    pila.push(origen);
    while (!pila.vacia())
    {
        int actual = pila.pop();
        if (!visitado[actual])
        {
            cout << zonas[actual] << " ";
            visitado[actual] = true;
            NodoArista *a = adyacencia[actual];
            while (a != NULL)
            {
                if (!visitado[a->destino])
                    pila.push(a->destino);
                a = a->sig;
            }
        }
    }
    cout << endl;
}

void Grafo::mostrarZonas()
{
    for (int i = 0; i < MAX_ZONAS; i++)
        cout << i + 1 << ". " << zonas[i] << " (tarifa de zona $"
             << tarifaZona[i] << ")" << endl;
}

void Grafo::mostrarMatriz()
{
    cout << setw(13) << " ";
    for (int j = 0; j < MAX_ZONAS; j++)
        cout << setw(13) << zonas[j];
    cout << endl;
    for (int i = 0; i < MAX_ZONAS; i++)
    {
        cout << setw(13) << zonas[i];
        for (int j = 0; j < MAX_ZONAS; j++)
        {
            if (matriz[i][j] == INF)
                cout << setw(13) << "-";
            else
                cout << setw(13) << matriz[i][j];
        }
        cout << endl;
    }
}

void Grafo::mostrarLista()
{
    for (int i = 0; i < MAX_ZONAS; i++)
    {
        cout << zonas[i] << ": ";
        NodoArista *a = adyacencia[i];
        while (a != NULL)
        {
            cout << zonas[a->destino] << "(" << a->costo << ") ";
            a = a->sig;
        }
        cout << endl;
    }
}

// ---------- Arbol binario de busqueda ----------
NodoArbol::NodoArbol(string n)
{
    nombre = n;
    izq = NULL;
    der = NULL;
}

Arbol::Arbol()
{
    raiz = NULL;
    insertar("Oblatos");
    insertar("Americana");
    insertar("Tlaquepaque");
    insertar("Centro");
    insertar("Zapopan");
}

Arbol::~Arbol() { destruir(raiz); }

void Arbol::destruir(NodoArbol *nodo)
{
    if (nodo != NULL)
    {
        destruir(nodo->izq);
        destruir(nodo->der);
        delete nodo;
    }
}

// Insercion: si el subarbol esta vacio se crea la hoja; si no, izquierda o derecha.
void Arbol::insertar(NodoArbol *&nodo, string nombre)
{
    if (nodo == NULL)
        nodo = new NodoArbol(nombre);
    else if (nombre < nodo->nombre)
        insertar(nodo->izq, nombre);
    else
        insertar(nodo->der, nombre);
}

void Arbol::insertar(string nombre) { insertar(raiz, nombre); }

void Arbol::mostrar(NodoArbol *nodo, int nivel)
{
    if (nodo != NULL)
    {
        for (int i = 0; i < nivel; i++)
            cout << "  ";
        cout << "- " << nodo->nombre << endl;
        mostrar(nodo->izq, nivel + 1);
        mostrar(nodo->der, nivel + 1);
    }
}

void Arbol::mostrar() { mostrar(raiz, 0); }

void Arbol::recorrePreorder(NodoArbol *nodo)
{
    if (nodo != NULL)
    {
        cout << nodo->nombre << " ";
        recorrePreorder(nodo->izq);
        recorrePreorder(nodo->der);
    }
}

void Arbol::recorreInorder(NodoArbol *nodo)
{
    if (nodo != NULL)
    {
        recorreInorder(nodo->izq);
        cout << nodo->nombre << " ";
        recorreInorder(nodo->der);
    }
}

void Arbol::recorrePostorder(NodoArbol *nodo)
{
    if (nodo != NULL)
    {
        recorrePostorder(nodo->izq);
        recorrePostorder(nodo->der);
        cout << nodo->nombre << " ";
    }
}

void Arbol::recorrePreorder()
{
    recorrePreorder(raiz);
    cout << endl;
}

void Arbol::recorreInorder()
{
    recorreInorder(raiz);
    cout << endl;
}

void Arbol::recorrePostorder()
{
    recorrePostorder(raiz);
    cout << endl;
}
