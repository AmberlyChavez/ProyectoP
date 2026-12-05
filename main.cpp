// Puzzle-8 con búsqueda A*
#include <iostream>

#include "Aplicacion.h"

// Punto de entrada: crea la aplicación y la ejecuta.
int main() {
    Aplicacion aplicacion;
    if (!aplicacion.listo()) {
        std::cerr << "No se pudo crear la ventana.\n";
        return 1;
    }
    aplicacion.ejecutar();
    return 0;
}
