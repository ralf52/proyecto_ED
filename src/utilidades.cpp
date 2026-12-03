#include "utilidades.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <system_error>
#include <vector>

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
bool cargarCatalogoCD(LDCircularEnc &conductores)
{
    const string ruta = "conductores.dat";
    error_code error;
    bool existe = filesystem::exists(ruta, error);
    if (error)
    {
        cout << "No se pudo verificar conductores.dat: " << error.message()
             << ".\n";
        return false;
    }
    if (!existe)
        return true;

    ifstream archivo(ruta, ios::binary);
    if (!archivo.is_open())
    {
        cout << "No se pudo abrir conductores.dat para cargarlo.\n";
        return false;
    }

    vector<Conductor> registros;
    char registro[60];
    int numero = 0;
    while (archivo.read(registro, sizeof(registro)))
    {
        numero++;
        string contenido(registro, sizeof(registro));
        while (!contenido.empty() && contenido.back() == ' ')
            contenido.pop_back();

        vector<string> campos;
        string campo;
        stringstream flujo(contenido);
        while (getline(flujo, campo, '|'))
            campos.push_back(campo);

        if ((campos.size() != 3 && campos.size() != 5) ||
            campos[0].empty() || campos[1].empty() || campos[2].empty())
        {
            cout << "Registro " << numero
                 << " invalido en conductores.dat; no se guardara el catalogo.\n";
            return false;
        }

        try
        {
            size_t caracteresLeidos = 0;
            int codigo = stoi(campos[0], &caracteresLeidos);
            if (caracteresLeidos != campos[0].size() || codigo <= 0)
                throw invalid_argument("codigo invalido");

            float calificacion = 0;
            float tarifaBase = 0;
            if (campos.size() == 5)
            {
                calificacion = stof(campos[3], &caracteresLeidos);
                if (caracteresLeidos != campos[3].size() ||
                    calificacion < 0 || calificacion > 5)
                    throw invalid_argument("calificacion invalida");

                tarifaBase = stof(campos[4], &caracteresLeidos);
                if (caracteresLeidos != campos[4].size())
                    throw invalid_argument("tarifa invalida");
            }

            for (size_t i = 0; i < registros.size(); i++)
            {
                if (registros[i].getCodigo() == codigo)
                    throw invalid_argument("codigo duplicado");
            }
            if (registros.size() >= MAX_CONDUCTORES)
                throw invalid_argument("se excedio el maximo de conductores");

            registros.push_back(Conductor(codigo, campos[1], campos[2],
                                          calificacion, tarifaBase));
        }
        catch (const exception &e)
        {
            cout << "Registro " << numero << " invalido en conductores.dat ("
                 << e.what() << "); no se guardara el catalogo.\n";
            return false;
        }
    }

    if (!archivo.eof() || archivo.gcount() != 0)
    {
        cout << "conductores.dat contiene un registro incompleto o no se pudo "
                "leer por completo; no se guardara el catalogo.\n";
        return false;
    }

    for (size_t i = 0; i < registros.size(); i++)
        conductores.agregar(registros[i]);
    cout << "Conductores cargados: " << registros.size() << ".\n";
    return true;
}

bool guardarCatalogoCD(LDCircularEnc &conductores)
{
    int total = conductores.getCantidad();
    if (total > MAX_CONDUCTORES)
    {
        cout << "No se guardo conductores.dat: se excedio el maximo de "
                "conductores.\n";
        return false;
    }

    Conductor arreglo[MAX_CONDUCTORES];
    conductores.copiarA(arreglo, total);
    vector<string> registros;
    for (int i = 0; i < total; i++)
    {
        string proveedor = arreglo[i].getProveedor();
        string nombre = arreglo[i].getNombre();
        if (proveedor.find('|') != string::npos ||
            nombre.find('|') != string::npos)
        {
            cout << "No se guardo conductores.dat: proveedor y nombre no "
                    "pueden contener '|'.\n";
            return false;
        }

        string registro =
            to_string(arreglo[i].getCodigo()) + "|" + proveedor + "|" +
            nombre + "|" + to_string(arreglo[i].getCalificacion()) + "|" +
            to_string(arreglo[i].getTarifaBase());
        if (registro.size() > 60)
        {
            cout << "No se guardo conductores.dat: el registro del conductor "
                 << arreglo[i].getCodigo() << " excede 60 bytes.\n";
            return false;
        }
        registro.resize(60, ' ');
        registros.push_back(registro);
    }

    ofstream archivo("conductores.dat", ios::binary);
    if (!archivo.is_open())
    {
        cout << "No se pudo guardar conductores.dat.\n";
        return false;
    }
    for (size_t i = 0; i < registros.size(); i++)
        archivo.write(registros[i].c_str(), 60);
    archivo.close();
    if (!archivo)
    {
        cout << "Ocurrio un error al escribir conductores.dat.\n";
        return false;
    }
    return true;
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
