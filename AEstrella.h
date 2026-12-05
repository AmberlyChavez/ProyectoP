#ifndef AESTRELLA_H
#define AESTRELLA_H

#include <vector>

#include "Heuristica.h"
#include "Tablero.h"

// Un paso de la solución: qué pieza se mueve y en qué celda estaba antes de moverse.
struct PasoSolucion {
    int pieza;
    int celda;
};

// Resultado de una búsqueda A*.
struct ResultadoBusqueda {
    bool solucionCompleta = false;                      // true si se llegó a la meta
    std::vector<PasoSolucion> pasos;                    // Movimientos a realizar, en orden
    std::vector<Tablero> traza;                         // Estados desde el inicial (incluido) en adelante
    int nodosGenerados = 0;                             // Tamaño del árbol de búsqueda
    int nodosExpandidos = 0;                            // Nodos de los que se generaron sucesores
    double milisegundos = 0.0;                          // Tiempo que tardó la búsqueda
};

// Algoritmo A*: expande siempre el nodo con menor f(n) = g(n) + h(n).
// El árbol de búsqueda se guarda en un arreglo (cada nodo conoce a su padre)
// y la lista de pendientes es una cola de prioridad.
class AEstrella {
public:
    explicit AEstrella(const Heuristica& heuristicaUsada);

    // profundidadMaxima: altura máxima del árbol (-1 = sin límite).
    // maxNodos: tope de nodos generados para no agotar la memoria.
    // Si no se llega a la meta, devuelve la ruta hacia el nodo con menor f(n) del árbol
    // (el más cercano a la solución), de modo que su primer paso sirve como sugerencia.
    ResultadoBusqueda buscar(const Tablero& inicio, const Tablero& meta,
                             int profundidadMaxima, int maxNodos) const;

private:
    struct Nodo {
        Tablero estado;
        int g;                                          // Costo real: movimientos desde el inicio
        int h;                                          // Estimación hacia la meta
        int padre;                                      // Índice del nodo padre (-1 en la raíz)
        int celda;                                      // Celda de la pieza movida para llegar aquí
        int pieza;                                      // Valor de la pieza movida
    };

    struct Entrada {                                    // Elemento de la cola de prioridad
        int f;
        int h;
        int indice;                                     // Posición del nodo en el arreglo del árbol
        bool operator<(const Entrada& otra) const {
            if (f != otra.f) return f < otra.f;
            if (h != otra.h) return h < otra.h;         // Desempate: el más cercano a la meta
            return indice > otra.indice;
        }
    };

    const Heuristica& heuristica;

    void reconstruir(const std::vector<Nodo>& arbol, int indiceFinal, ResultadoBusqueda& resultado) const;
};

#endif
