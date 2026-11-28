#pragma once
#include <iostream>

// Nodo simple de enteros (igual al de clase).
// Lo usan la rotacion de conductores y la cola/pila de los recorridos del grafo.
class Nodo
{
    int valor;

  public:
    Nodo *sig;
    Nodo(int v)
    {
        valor = v;
        sig = NULL;
    }
    int getValor() { return valor; }
};
