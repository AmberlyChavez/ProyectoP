#ifndef TABLERO_H
#define TABLERO_H

#include <array>
#include <random>
#include <vector>

// Representa una configuración del puzzle-8: una cuadrícula de 3x3.
// Las celdas se numeran de 0 a 8 (fila por fila) y el valor 0 es el hueco.
class Tablero {
public:
    static constexpr int LADO = 3;
    static constexpr int TOTAL = LADO * LADO;

    Tablero();                                         // Crea la meta clásica: 1 2 3 / 4 5 6 / 7 8 _
    explicit Tablero(const std::array<int, TOTAL>& valores);

    // ----- Consultas -----
    int obtener(int indice) const;                     // Valor de la celda (0 = hueco)
    int indiceHueco() const;                           // Celda donde está el hueco
    static int filaDe(int indice) { return indice / LADO; }
    static int columnaDe(int indice) { return indice % LADO; }
    bool puedeMover(int indice) const;                 // ¿La pieza de esa celda está junto al hueco?
    std::vector<int> movimientosLegales() const;       // Celdas de las piezas que pueden moverse
    unsigned long long clave() const;                  // Identificador único del estado (para tablas hash)

    // ----- Modificaciones -----
    bool mover(int indice);                            // Desliza la pieza de esa celda hacia el hueco
    void intercambiar(int a, int b);                   // Intercambia dos celdas (lo usa el editor)

    // ----- Resolubilidad -----
    int contarInversiones() const;                     // Inversiones ignorando el hueco
    bool esResoluble(const Tablero& meta) const;       // ¿Existe una secuencia de movimientos hacia 'meta'?

    // ----- Generación de juegos -----
    // Parte de la meta y aplica 'pasos' movimientos aleatorios (siempre tiene solución).
    static Tablero generarPorMovimientos(const Tablero& meta, int pasos, std::mt19937& rng);
    // Baraja las piezas por completo y solo acepta configuraciones con solución.
    static Tablero generarAleatorio(const Tablero& meta, std::mt19937& rng);

    bool operator==(const Tablero& otro) const { return celdas == otro.celdas; }
    bool operator!=(const Tablero& otro) const { return !(*this == otro); }

private:
    std::array<int, TOTAL> celdas;                     // Contenido de las 9 celdas
};

#endif
