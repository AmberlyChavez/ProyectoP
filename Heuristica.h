#ifndef HEURISTICA_H
#define HEURISTICA_H

#include <cstdlib>
#include <string>

#include "Tablero.h"

// Clase abstracta: estima cuántos movimientos faltan para llegar de un estado a la meta.
// A* trabaja con esta interfaz sin saber qué heurística concreta recibe (polimorfismo).
class Heuristica {
public:
    virtual ~Heuristica() {}
    virtual int calcular(const Tablero& actual, const Tablero& meta) const = 0;
    virtual std::string nombre() const = 0;
};

// h(n) = suma de |fila actual - fila meta| + |columna actual - columna meta| de cada pieza.
// Es admisible y consistente, por lo que A* garantiza la solución óptima.
class DistanciaManhattan : public Heuristica {
public:
    int calcular(const Tablero& actual, const Tablero& meta) const override {
        int posicionMeta[Tablero::TOTAL];               // Celda meta de cada valor
        for (int i = 0; i < Tablero::TOTAL; ++i) posicionMeta[meta.obtener(i)] = i;
        int suma = 0;
        for (int i = 0; i < Tablero::TOTAL; ++i) {
            int valor = actual.obtener(i);
            if (valor == 0) continue;                   // El hueco no cuenta
            int destino = posicionMeta[valor];
            suma += std::abs(Tablero::filaDe(i) - Tablero::filaDe(destino)) +
                    std::abs(Tablero::columnaDe(i) - Tablero::columnaDe(destino));
        }
        return suma;
    }
    std::string nombre() const override { return "Manhattan"; }
};

// h(n) = número de piezas que no están en su posición meta (más simple, menos informada).
class PiezasMalColocadas : public Heuristica {
public:
    int calcular(const Tablero& actual, const Tablero& meta) const override {
        int cuenta = 0;
        for (int i = 0; i < Tablero::TOTAL; ++i)
            if (actual.obtener(i) != 0 && actual.obtener(i) != meta.obtener(i)) ++cuenta;
        return cuenta;
    }
    std::string nombre() const override { return "Hamming"; }
};

#endif
