#include <clocale>
#include <iostream>

#include "conductor.h"
#include "menu.h"
#include "pasajeros.h"
#include "utilidades.h"
#include "viajes.h"
#include "zonas.h"

using namespace std;

int main()
{
    // poner la terminal en windows-1252 para mostrarse correctamente en codeblocks
    setlocale(LC_ALL, "Spanish_Spain.1252");

    float tarifaKm;
    cargarConfig(tarifaKm);

    Menu interfaz;                 // Lista Doble Circular sin Enc.
    interfaz.agregarOpciones();
    LDCircularEnc conductores;     // Lista Doble Circular con Enc.
    LSimpleEnc pasajeros;          // Lista Simple Lineal con Enc.
    Cola solicitudes;              // Cola
    Pila historial;                // Pila
    LDoble historialLista;         // Lista Doble Lineal sin Enc.
    LDobleEnc viajesActivos;       // Lista Doble Lineal con Enc.
    LSimple viajesDelDia;          // Lista Simple Lineal sin Enc.
    LSCircularSE rotacion;         // Lista Simple Circular sin Enc.
    LSCircularEnc catalogoZonas;   // Lista Simple Circular con Enc.
    Grafo grafo;                   // Matriz y Lista de adyacencia
    Arbol arbol;                   // Arbol binario de busqueda

    bool catalogoCargado = cargarCatalogoCD(conductores);
    if (catalogoCargado)
    {
        Conductor arreglo[MAX_CONDUCTORES];
        int total = 0;
        conductores.copiarA(arreglo, total);
        for (int i = 0; i < total; i++)
            rotacion.agregarFinal(arreglo[i].getCodigo());
    }
    else
        cout << "El catalogo no se pudo cargar; se deshabilito su guardado "
                "para evitar perder datos.\n";

    for (int i = 0; i < MAX_ZONAS; i++)
        catalogoZonas.agregarFinal(grafo.getNombre(i));

    guardarLog("Sistema iniciado");
    int siguienteViaje = 1;
    int opcion = 0;

    while (opcion != 12)
    {
        interfaz.seleccionar(opcion);

        switch (opcion)
        {
        case 1:
        {
            int codigo = leerEntero("Codigo del pasajero: ");
            if (pasajeros.buscar(codigo) != NULL)
                cout << "Ese codigo ya existe.\n";
            else
            {
                string nombre = leerTexto("Nombre: ");
                string telefono = leerTexto("Telefono: ");
                pasajeros.agregar(DatosPasajeros(codigo, nombre, telefono));
                guardarLog("Pasajero registrado: " + nombre);
                cout << "Pasajero registrado.\n";
            }
            break;
        }
        case 2:
        {
            int codigo = leerEntero("Codigo del conductor: ");
            if (conductores.buscarCodigo(codigo) != NULL)
                cout << "Ese codigo ya existe.\n";
            else
            {
                string proveedor = leerTexto("Proveedor: ");
                string nombre = leerTexto("Nombre: ");
                if (conductores.buscarLineal(nombre) != NULL)
                    cout << "Ya existe un conductor con ese nombre.\n";
                else
                {
                    float calificacion = -1;
                    while (calificacion < 0 || calificacion > 5)
                    {
                        calificacion = leerReal("Calificacion (0 a 5): ");
                        if (calificacion < 0 || calificacion > 5)
                            cout << "La calificacion debe estar entre 0 y 5.\n";
                    }
                    float base = leerReal("Tarifa base: ");
                    conductores.agregar(Conductor(codigo, proveedor, nombre,
                                                  calificacion, base));
                    rotacion.agregarFinal(codigo);
                    guardarLog("Conductor registrado: " + nombre);
                    cout << "Conductor registrado.\n";
                }
            }
            break;
        }
        case 3:
            cout << "\nCONDUCTORES\n";
            conductores.mostrar();
            cout << "\nPASAJEROS\n";
            pasajeros.mostrar();
            break;
        case 4:
        {
            int pasajeroCodigo = leerEntero("Codigo del pasajero: ");
            DatosPasajeros *pasajero = pasajeros.buscar(pasajeroCodigo);
            if (pasajero == NULL)
                cout << "El pasajero no esta registrado.\n";
            else
            {
                cout << "\nZonas:\n";
                grafo.mostrarZonas();
                int origen = leerEntero("Zona de origen (1-5): ") - 1;
                int destino = leerEntero("Zona de destino (1-5): ") - 1;
                if (origen < 0 || origen >= MAX_ZONAS || destino < 0 ||
                    destino >= MAX_ZONAS || origen == destino)
                    cout << "Zonas invalidas o iguales.\n";
                else
                {
                    int distancia = grafo.rutaMejor(origen, destino, true);
                    if (distancia < 0)
                        cout << "No existe ruta entre esas zonas.\n";
                    else
                    {
                        float tarifa = distancia * tarifaKm +
                                       grafo.getTarifaZona(origen);
                        Viaje viaje(siguienteViaje, pasajero->getNombre(),
                                    grafo.getNombre(origen),
                                    grafo.getNombre(destino), "Pendiente",
                                    distancia, tarifa);
                        solicitudes.encolar(viaje);
                        viajesDelDia.agregar(viaje);
                        cout << "Solicitud #" << siguienteViaje
                             << " encolada. Distancia: " << distancia
                             << " km.\n";
                        siguienteViaje++;
                        guardarLog("Solicitud de viaje encolada");
                    }
                }
            }
            break;
        }
        case 5:
        {
            if (solicitudes.vacia())
                cout << "No hay solicitudes pendientes.\n";
            else
            {
                // Busca el siguiente conductor disponible segun la rotacion
                Conductor *conductor = NULL;
                int turnos = rotacion.contar();
                for (int i = 0; i < turnos && conductor == NULL; i++)
                {
                    Conductor *candidato =
                        conductores.buscarCodigo(rotacion.getActual());
                    if (candidato->estaDisponible())
                        conductor = candidato;
                    rotacion.rotar();
                }

                if (conductor == NULL)
                    cout << "No hay conductores disponibles.\n";
                else
                {
                    Viaje pendiente = solicitudes.desencolar();
                    Viaje viaje(pendiente.getCodigo(), pendiente.getPasajero(),
                                pendiente.getOrigen(), pendiente.getDestino(),
                                conductor->getNombre(),
                                pendiente.getDistancia(),
                                pendiente.getTarifa() +
                                    conductor->getTarifaBase());
                    conductor->setDisponible(false);
                    historial.push(viaje);
                    historialLista.agregar(viaje);
                    viajesActivos.agregar(viaje);
                    viaje.mostrar();
                    guardarLog("Viaje asignado al conductor: " +
                               conductor->getNombre());
                }
            }
            break;
        }
        case 6:
        {
            int codigo = leerEntero("Codigo del viaje a finalizar: ");
            Viaje viaje;
            if (viajesActivos.eliminarCodigo(codigo, viaje))
            {
                Conductor *conductor =
                    conductores.buscarLineal(viaje.getConductor());
                if (conductor != NULL)
                    conductor->setDisponible(true);
                cout << "Viaje finalizado. " << viaje.getConductor()
                     << " vuelve a estar disponible.\n";
                guardarLog("Viaje finalizado: " + to_string(codigo));
            }
            else
                cout << "No hay un viaje activo con ese codigo.\n";
            break;
        }
        case 7:
            mostrarViajes(solicitudes, viajesDelDia, viajesActivos, historial,
                          historialLista);
            break;
        case 8:
            if (historial.vacia())
                cout << "No hay viaje para deshacer.\n";
            else
            {
                Viaje viaje = historial.pop();
                historialLista.eliminarFinal();
                Viaje activo;
                if (viajesActivos.eliminarCodigo(viaje.getCodigo(), activo))
                {
                    Conductor *conductor =
                        conductores.buscarLineal(viaje.getConductor());
                    if (conductor != NULL)
                        conductor->setDisponible(true);
                }
                cout << "Viaje deshecho: " << viaje.getCodigo() << endl;
                guardarLog("Ultimo viaje deshecho");
            }
            break;
        case 9:
        {
            Conductor arreglo[MAX_CONDUCTORES];
            int total = 0;
            conductores.copiarA(arreglo, total);
            if (total == 0)
                cout << "No hay conductores registrados.\n";
            else
            {
                ordenarBurbuja(arreglo, total, true);
                cout << "Conductores ordenados por calificacion:\n";
                for (int i = 0; i < total; i++)
                    arreglo[i].mostrarDatos();

                // la binaria necesita el arreglo ordenado por el campo buscado
                ordenarBurbuja(arreglo, total, false);
                cout << "\nConductores ordenados por codigo:\n";
                for (int i = 0; i < total; i++)
                    arreglo[i].mostrarDatos();
                int codigo = leerEntero("\nCodigo para busqueda binaria: ");
                int posicion = buscarBinaria(arreglo, total, codigo);
                if (posicion < 0)
                    cout << "No encontrado en el arreglo ordenado.\n";
                else
                    cout << "Encontrado en la posicion " << posicion << ": "
                         << arreglo[posicion].getNombre() << endl;

                string nombre = leerTexto("Nombre para busqueda lineal: ");
                Conductor *encontrado = conductores.buscarLineal(nombre);
                if (encontrado == NULL)
                    cout << "No encontrado.\n";
                else
                    cout << "Encontrado: " << encontrado->getNombre()
                         << " (codigo " << encontrado->getCodigo() << ")\n";
            }
            break;
        }
        case 10:
        {
            cout << "\nCATALOGO DE ZONAS (lista circular con encabezado):\n";
            catalogoZonas.mostrar();
            cout << "\nMATRIZ DE ADYACENCIA:\n";
            grafo.mostrarMatriz();
            cout << "\nLISTA DE ADYACENCIA:\n";
            grafo.mostrarLista();
            cout << "\nRECORRIDO EN ANCHURA desde Centro: ";
            grafo.recorridoAnchura(0);
            cout << "RECORRIDO EN PROFUNDIDAD desde Centro: ";
            grafo.recorridoProfundidad(0);
            cout << "\nARBOL DE ZONAS:\n";
            arbol.mostrar();
            cout << "Preorder:  ";
            arbol.recorrePreorder();
            cout << "Inorder:   ";
            arbol.recorreInorder();
            cout << "Postorder: ";
            arbol.recorrePostorder();
            cout << "\nROTACION DE CONDUCTORES:\n";
            rotacion.mostrar(conductores);
            break;
        }
        case 11:
            if (!catalogoCargado)
                cout << "No se guardo conductores.dat porque el catalogo "
                        "original no se pudo cargar.\n";
            else if (guardarCatalogoCD(conductores))
            {
                cout << "Se guardo conductores.dat (el log se guarda solo).\n";
                cout << "Tarifa por km: $" << tarifaKm << "\n\n";
                leerCatalogoCD();
            }
            break;
        case 12:
            cout << "\nPrograma terminado.\n";
            break;
        default:
            cout << "\nOpcion invalida.\n";
        }

        if (opcion != 12)
        {
            cout << "\nPresione Enter para volver al menu...";
            while (teclado::leer() != teclado::Enter)
            {
            }
        }
    }

    guardarLog("Sistema cerrado");
    return 0;
}
