#pragma once

#include <iostream>
#include <stdexcept>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

namespace teclado
{
enum Codigo
{
    Enter = 13,
    Izquierda = 1000,
    Derecha = 1001
};

#ifdef _WIN32
inline int leer()
{
    int tecla = _getch();
    if (tecla == 13)
        return Enter;
    if (tecla == 0 || tecla == 224)
    {
        int flecha = _getch();
        if (flecha == 75 || flecha == 72)
            return Izquierda;
        if (flecha == 77 || flecha == 80)
            return Derecha;
    }
    return tecla;
}
#else
class ModoTerminal
{
    termios original;

  public:
    ModoTerminal()
    {
        if (tcgetattr(STDIN_FILENO, &original) == -1)
            throw std::runtime_error("No se pudo leer la configuracion de la terminal.");

        termios temporal = original;
        temporal.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
        temporal.c_cc[VMIN] = 1;
        temporal.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &temporal) == -1)
            throw std::runtime_error("No se pudo configurar la terminal para leer teclas.");
    }

    ~ModoTerminal()
    {
        tcsetattr(STDIN_FILENO, TCSANOW, &original);
    }
};

inline char leerCaracter()
{
    char caracter;
    if (!std::cin.get(caracter))
        throw std::runtime_error("No se pudo leer una tecla de la terminal.");
    return caracter;
}

inline int leer()
{
    ModoTerminal modo;
    char tecla = leerCaracter();
    if (tecla == '\r' || tecla == '\n')
        return Enter;
    if (tecla != '\033')
        return static_cast<unsigned char>(tecla);

    char inicioSecuencia = leerCaracter();
    if (inicioSecuencia != '[' && inicioSecuencia != 'O')
        return -1;

    char flecha = leerCaracter();
    if (flecha == 'A' || flecha == 'D')
        return Izquierda;
    if (flecha == 'B' || flecha == 'C')
        return Derecha;
    return -1;
}
#endif
}
