#pragma once
#include <conio.h>
#include <iostream>
#include <string>

using namespace std;

class NodoMenu
{
  public:
    int numero;
    string texto;
    NodoMenu *sig;
    NodoMenu *ant;
    NodoMenu(int n, string t)
    {
        numero = n;
        texto = t;
        sig = NULL;
        ant = NULL;
    }
};

// Lista Doble Circular sin Encabezado (solo inicio): navegacion del menu.
// "actual" es solo el cursor del menu, no un encabezado.
class Menu
{
    NodoMenu *inicio;
    NodoMenu *actual;

  public:
    Menu()
    {
        inicio = NULL;
        actual = NULL;
    }
    ~Menu()
    {
        if (inicio != NULL)
        {
            NodoMenu *aux = inicio->sig;
            while (aux != inicio)
            {
                NodoMenu *borrar = aux;
                aux = aux->sig;
                delete borrar;
            }
            delete inicio;
        }
    }

    void agregarFinal(int numero, string texto)
    {
        NodoMenu *nuevo = new NodoMenu(numero, texto);
        if (inicio == NULL)
        {
            nuevo->sig = nuevo;
            nuevo->ant = nuevo;
            inicio = nuevo;
            actual = nuevo;
        }
        else
        {
            NodoMenu *ultimo = inicio->ant;
            nuevo->sig = inicio;
            nuevo->ant = ultimo;
            ultimo->sig = nuevo;
            inicio->ant = nuevo;
        }
    }

    void agregarOpciones()
    {
        agregarFinal(1, "Registrar pasajero");
        agregarFinal(2, "Registrar conductor");
        agregarFinal(3, "Listar catalogos");
        agregarFinal(4, "Solicitar viaje");
        agregarFinal(5, "Asignar viaje");
        agregarFinal(6, "Finalizar viaje");
        agregarFinal(7, "Ver viajes e historial");
        agregarFinal(8, "Deshacer ultimo viaje");
        agregarFinal(9, "Busquedas y ordenamiento");
        agregarFinal(10, "Ver zonas, grafo, arbol y rotacion");
        agregarFinal(11, "Guardar archivos");
        agregarFinal(12, "Salir");
    }

    void mostrar()
    {
        cout << "\033[2J\033[H"; // limpia pantalla (ANSI)
        cout << "===== UBERCLONE TERMINAL =====\n\n";
        if (inicio == NULL)
            cout << "Menu vacio.\n";
        else
        {
            NodoMenu *aux = inicio;
            do
            {
                if (aux == actual)
                    cout << " >> " << aux->numero << ". " << aux->texto << endl;
                else
                    cout << "    " << aux->numero << ". " << aux->texto << endl;
                aux = aux->sig;
            } while (aux != inicio);
            cout << "\n[Flecha izquierda] anterior   [Flecha derecha] siguiente"
                 << "   [Enter] seleccionar\n";
        }
    }

    void navegarDerecha()
    {
        if (actual != NULL)
            actual = actual->sig;
    }

    void navegarIzquierda()
    {
        if (actual != NULL)
            actual = actual->ant;
    }

    // Navega con las flechas de Windows y selecciona con Enter.
    void seleccionar(int &opcion)
    {
        bool elegido = false;
        while (!elegido && actual != NULL)
        {
            mostrar();
            int tecla = _getch();
            if (tecla == 13)
            {
                opcion = actual->numero;
                elegido = true;
            }
            else if (tecla == 224 || tecla == 0)
            {
                int flecha = _getch();
                if (flecha == 77 || flecha == 80)
                    navegarDerecha();
                else if (flecha == 75 || flecha == 72)
                    navegarIzquierda();
            }
        }
    }
};
