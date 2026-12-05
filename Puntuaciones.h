#ifndef PUNTUACIONES_H
#define PUNTUACIONES_H

#include <string>
#include <vector>

// Datos que se guardan de cada jugador.
struct RegistroJugador {
    std::string alias;
    int puntos;
    std::string fecha;                                  // Fecha de la última partida con puntos
};

// Administra el archivo de texto de puntuaciones (una línea por jugador: alias;puntos;fecha).
class GestorPuntuaciones {
public:
    explicit GestorPuntuaciones(const std::string& nombreArchivo);

    void cargar();                                      // Lee el archivo (si no existe, queda vacío)
    void guardar() const;                               // Escribe todos los registros
    int sumarPuntos(const std::string& alias, int puntos);   // Acumula puntos; devuelve el total del jugador
    std::vector<RegistroJugador> reporteOrdenado() const;    // De mayor a menor puntuación

    static std::string limpiarAlias(const std::string& alias);   // Quita ';', espacios sobrantes y limita a 12 caracteres

private:
    std::string archivo;
    std::vector<RegistroJugador> registros;

    static std::string fechaActual();
    static std::string aMinusculas(const std::string& texto);
};

#endif
