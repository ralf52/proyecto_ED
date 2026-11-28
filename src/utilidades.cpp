#include "utilidades.h"

#include <fstream>
#include <iostream>

// ---------- Lectura validada ----------
int leerEntero(string mensaje)
{
    string entrada;
    int valor = 0;
    bool valido = false;
    while (!valido)
    {
        cout << mensaje;
        getline(cin, entrada);
        valido = !entrada.empty() && entrada.size() < 10;
        for (size_t i = 0; i < entrada.size(); i++)
            if (entrada[i] < '0' || entrada[i] > '9')
                valido = false;
        if (valido)
            valor = stoi(entrada);
        else
            cout << "Entrada invalida (solo numeros enteros).\n";
    }
    return valor;
}

float leerReal(string mensaje)
{
    string entrada;
    float valor = 0;
    bool valido = false;
    while (!valido)
    {
        cout << mensaje;
        getline(cin, entrada);
        int puntos = 0;
        valido = !entrada.empty() && entrada.size() < 10 && entrada != ".";
        for (size_t i = 0; i < entrada.size(); i++)
        {
            if (entrada[i] == '.')
                puntos++;
            else if (entrada[i] < '0' || entrada[i] > '9')
                valido = false;
        }
        if (puntos > 1)
            valido = false;
        if (valido)
            valor = stof(entrada);
        else
            cout << "Entrada invalida (solo numeros).\n";
    }
    return valor;
}

string leerTexto(string mensaje)
{
    string entrada;
    bool valido = false;
    while (!valido)
    {
        cout << mensaje;
        getline(cin, entrada);
        valido = !entrada.empty();
        if (!valido)
            cout << "No puede estar vacio.\n";
    }
    return entrada;
}

// ---------- Archivo de delimitadores: config.txt (clave|valor) ----------
void cargarConfig(float &tarifaKm)
{
    tarifaKm = 12.5f;
    ifstream archivo("config.txt");
    if (!archivo.is_open())
    {
        // si no existe, se crea con el valor por defecto
        ofstream nuevo("config.txt");
        nuevo << "tarifaKm|12.50" << endl;
        nuevo.close();
        return;
    }

    string clave, valor;
    getline(archivo, clave, '|'); // lectura anticipada
    while (!archivo.eof())
    {
        getline(archivo, valor);
        if (clave == "tarifaKm" && !valor.empty())
        {
            try
            {
                tarifaKm = stof(valor);
            }
            catch (...)
            {
                tarifaKm = 12.5f;
            }
        }
        getline(archivo, clave, '|');
    }
    archivo.close();
}

// ---------- Archivo LF: log.txt (una linea por evento, fin de linea LF) ----------
void guardarLog(string evento)
{
    ofstream archivo("log.txt", ios::app | ios::binary);
    if (archivo.is_open())
    {
        archivo << evento << '\n';
        archivo.close();
    }
    else
        cout << "No se pudo abrir log.txt.\n";
}

// ---------- Archivo CD: conductores.dat (registros de 60 bytes) ----------
void guardarCatalogoCD(LDCircularEnc &conductores)
{
    ofstream archivo("conductores.dat", ios::binary);
    if (!archivo.is_open())
    {
        cout << "No se pudo guardar conductores.dat.\n";
        return;
    }
    Conductor arreglo[MAX_CONDUCTORES];
    int total = 0;
    conductores.copiarA(arreglo, total);
    for (int i = 0; i < total; i++)
    {
        string registro = to_string(arreglo[i].getCodigo()) + "|" +
                          arreglo[i].getProveedor() + "|" +
                          arreglo[i].getNombre();
        registro.resize(60, ' '); // longitud fija: rellena o recorta a 60
        archivo.write(registro.c_str(), 60);
    }
    archivo.close();
}

void leerCatalogoCD()
{
    ifstream archivo("conductores.dat", ios::binary);
    if (!archivo.is_open())
    {
        cout << "Aun no existe conductores.dat.\n";
        return;
    }
    char registro[61];
    int numero = 0;
    while (archivo.read(registro, 60))
    {
        registro[60] = '\0';
        numero++;
        cout << "Registro " << numero << ": " << registro << endl;
    }
    archivo.close();
}

// ---------- Ordenamiento burbuja con bandera ----------
// porCalificacion = true: mayor calificacion primero. false: por codigo.
void ordenarBurbuja(Conductor arreglo[], int total, bool porCalificacion)
{
    bool bandera = true;
    for (int i = total - 1; i > 0 && bandera; i--)
    {
        bandera = false;
        for (int j = 0; j < i; j++)
        {
            bool cambiar;
            if (porCalificacion)
                cambiar = arreglo[j].getCalificacion() <
                          arreglo[j + 1].getCalificacion();
            else
                cambiar = arreglo[j].getCodigo() > arreglo[j + 1].getCodigo();

            if (cambiar)
            {
                Conductor aux = arreglo[j];
                arreglo[j] = arreglo[j + 1];
                arreglo[j + 1] = aux;
                bandera = true;
            }
        }
    }
}

// ---------- Busqueda binaria (el arreglo debe estar ordenado por codigo) ----------
int buscarBinaria(Conductor arreglo[], int total, int codigo)
{
    int bajo = 0;
    int alto = total - 1;
    while (bajo <= alto)
    {
        int central = (bajo + alto) / 2;
        int valorCentral = arreglo[central].getCodigo();
        if (valorCentral == codigo)
            return central;
        else if (valorCentral < codigo)
            bajo = central + 1;
        else
            alto = central - 1;
    }
    return -1;
}

void mostrarViajes(Cola &solicitudes, LSimple &viajesDelDia,
                   LDobleEnc &viajesActivos, Pila &historial, LDoble &lista)
{
    cout << "\nSOLICITUDES PENDIENTES (cola FIFO):\n";
    solicitudes.mostrar();
    cout << "\nVIAJES DEL DIA (lista simple):\n";
    viajesDelDia.mostrar();
    cout << "\nVIAJES ACTIVOS (lista doble con encabezado):\n";
    viajesActivos.mostrar();
    cout << "\nHISTORIAL LIFO (pila):\n";
    historial.mostrar();
    cout << "\nHISTORIAL hacia adelante (lista doble):\n";
    lista.mostrarAdelante();
    cout << "\nHISTORIAL hacia atras (lista doble):\n";
    lista.mostrarAtras();
}
