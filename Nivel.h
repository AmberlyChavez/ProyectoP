#ifndef NIVEL_H
#define NIVEL_H

#include <algorithm>
#include <memory>
#include <random>
#include <string>

#include "Heuristica.h"
#include "Tablero.h"

// Clase abstracta que define las reglas de un nivel de dificultad.
// Cada nivel concreto decide cómo se mezcla el tablero, cuántas sugerencias se permiten,
// el tiempo disponible y cómo se calculan los puntos (polimorfismo).
class Nivel {
public:
    virtual ~Nivel() {}

    // Nombre del nivel que se muestra en pantalla.
    virtual std::string nombre() const = 0;

    // Reglas resumidas del nivel (varias líneas separadas por '\n').
    virtual std::string descripcion() const = 0;

    // Genera un tablero inicial con solución hacia 'meta' según la dificultad.
    virtual Tablero generarJuego(const Tablero& meta, std::mt19937& rng) const = 0;

    // Número de sugerencias permitidas (-1 = ilimitadas).
    virtual int sugerenciasPermitidas() const = 0;

    // Tiempo máximo en segundos (0 = sin límite).
    virtual int tiempoLimite() const = 0;

    // Altura máxima del árbol de A* al sugerir un movimiento.
    virtual int profundidadSugerencia() const = 0;

    // Calcula los puntos obtenidos al resolver el puzzle.
    virtual int calcularPuntos(int movimientos, int segundos, int sugerenciasUsadas) const = 0;
};

// Nivel 1: mezcla suave, sugerencias ilimitadas (con penalización) y sin límite de tiempo.
class NivelFacil : public Nivel {
public:
    std::string nombre() const override { return "FÁCIL"; }

    std::string descripcion() const override {
        return "MEZCLA SUAVE (14 MOVIMIENTOS DESDE LA META)\n"
               "SUGERENCIAS ILIMITADAS, CADA UNA RESTA 50 PUNTOS\n"
               "SIN LÍMITE DE TIEMPO. PUNTOS BASE: 1000";
    }

    // Mezcla caminando 14 movimientos desde la meta.
    Tablero generarJuego(const Tablero& meta, std::mt19937& rng) const override {
        return Tablero::generarPorMovimientos(meta, 14, rng);
    }

    int sugerenciasPermitidas() const override { return -1; }
    int tiempoLimite() const override { return 0; }

    // Visión amplia: las sugerencias suelen ser la ruta óptima completa.
    int profundidadSugerencia() const override { return 24; }

    // 1000 puntos base menos penalizaciones por movimiento, tiempo y sugerencias (mínimo 100).
    int calcularPuntos(int movimientos, int segundos, int sugerenciasUsadas) const override {
        return std::max(100, 1000 - 10 * movimientos - segundos - 50 * sugerenciasUsadas);
    }
};

// Nivel 2: tablero muy desordenado, solo 3 sugerencias de visión corta y tiempo límite.
class NivelDificil : public Nivel {
public:
    std::string nombre() const override { return "DIFÍCIL"; }

    std::string descripcion() const override {
        return "TABLERO MUY DESORDENADO (ALEATORIO COMPLETO)\n"
               "SOLO 3 SUGERENCIAS DE VISIÓN CORTA, CADA UNA RESTA 150\n"
               "LÍMITE DE TIEMPO: 5:00. PUNTOS BASE: 3000";
    }

    // Baraja por completo y exige un tablero lejano de la meta (distancia Manhattan >= 14).
    Tablero generarJuego(const Tablero& meta, std::mt19937& rng) const override {
        DistanciaManhattan manhattan;
        Tablero tablero = Tablero::generarAleatorio(meta, rng);
        for (int intentos = 0; intentos < 1000 && manhattan.calcular(tablero, meta) < 14; ++intentos)
            tablero = Tablero::generarAleatorio(meta, rng);
        return tablero;
    }

    int sugerenciasPermitidas() const override { return 3; }
    int tiempoLimite() const override { return 300; }

    // Visión corta: las sugerencias son aproximadas, no siempre la ruta completa.
    int profundidadSugerencia() const override { return 8; }

    // 3000 puntos base menos penalizaciones más fuertes (mínimo 300).
    int calcularPuntos(int movimientos, int segundos, int sugerenciasUsadas) const override {
        return std::max(300, 3000 - 15 * movimientos - 3 * segundos - 150 * sugerenciasUsadas);
    }
};

// Fábrica: devuelve el nivel solicitado (1 = fácil, cualquier otro valor = difícil).
inline std::unique_ptr<Nivel> crearNivel(int numero) {
    if (numero == 1) return std::unique_ptr<Nivel>(new NivelFacil());
    return std::unique_ptr<Nivel>(new NivelDificil());
}

#endif
