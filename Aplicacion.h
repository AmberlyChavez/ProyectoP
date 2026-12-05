#ifndef APLICACION_H
#define APLICACION_H

#include <memory>
#include <random>
#include <string>

#include "raylib.h"
#include "Puntuaciones.h"

class Aplicacion;

// Clase abstracta de la que heredan todas las pantallas del juego (menú, modos, puntuaciones).
// La aplicación solo conoce esta interfaz y llama a los métodos virtuales (polimorfismo).
class Pantalla {
public:
    explicit Pantalla(Aplicacion& aplicacion) : app(aplicacion) {}
    virtual ~Pantalla() {}

    // Se llama al hacer clic izquierdo; recibe la posición del cursor.
    virtual void alHacerClic(Vector2) {}

    // Se llama al pulsar una tecla; recibe el código de tecla de raylib.
    virtual void alPulsarTecla(int) {}

    // Se llama al escribir un carácter de texto; recibe su código Unicode.
    virtual void alEscribirCaracter(int) {}

    // Actualiza la lógica de la pantalla; 'dt' son los segundos desde el cuadro anterior.
    virtual void actualizar(float dt) = 0;

    // Dibuja la pantalla.
    virtual void dibujar() = 0;

protected:
    Aplicacion& app;                                   // Acceso a los recursos compartidos
};

// Ventana principal: guarda los recursos compartidos y controla qué pantalla está activa.
class Aplicacion {
public:
    Aplicacion();
    ~Aplicacion();
    Aplicacion(const Aplicacion&) = delete;
    Aplicacion& operator=(const Aplicacion&) = delete;

    // Indica si la ventana se creó correctamente.
    bool listo() const { return IsWindowReady(); }

    // Ciclo principal del juego: entrada, lógica y dibujo hasta cerrar la ventana.
    void ejecutar();

    // Solicita cambiar de pantalla; se aplica al terminar el cuadro actual.
    void cambiarPantalla(std::unique_ptr<Pantalla> nueva);

    // Solicita cerrar el programa.
    void cerrar() { cerrando = true; }

    const Font& fuente() const { return fuente_; }
    GestorPuntuaciones& puntuaciones() { return puntuaciones_; }
    std::mt19937& generador() { return generador_; }

    std::string alias;                                 // Alias del jugador actual

private:
    Font fuente_;                                      // Fuente compartida por todas las pantallas
    bool fuentePropia;                                 // true si hay que descargar la fuente al salir
    bool cerrando;                                     // true cuando se pidió salir
    GestorPuntuaciones puntuaciones_;                  // Archivo de puntuaciones
    std::mt19937 generador_;                           // Generador de números aleatorios
    std::unique_ptr<Pantalla> actual;                  // Pantalla activa
    std::unique_ptr<Pantalla> siguiente;               // Pantalla pendiente de activarse
};

#endif
