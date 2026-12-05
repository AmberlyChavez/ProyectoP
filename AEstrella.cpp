#include "AEstrella.h"

#include <chrono>
#include <unordered_map>

#include "ColaPrioridad.h"
#include "Pila.h"

// Guarda la heurística que usará la búsqueda (por referencia: la clase base permite elegir cualquiera).
AEstrella::AEstrella(const Heuristica& heuristicaUsada) : heuristica(heuristicaUsada) {}

// Ejecuta A*: genera el árbol de búsqueda desde 'inicio', expandiendo siempre el nodo de menor f(n).
// Termina al encontrar la meta, al agotar los nodos pendientes o al alcanzar los límites indicados.
ResultadoBusqueda AEstrella::buscar(const Tablero& inicio, const Tablero& meta,
                                    int profundidadMaxima, int maxNodos) const {
    const auto tiempoInicial = std::chrono::steady_clock::now();
    ResultadoBusqueda resultado;

    std::vector<Nodo> arbol;                            // Todos los nodos generados
    std::unordered_map<unsigned long long, int> mejorCosto;  // Menor g conocido de cada estado
    ColaPrioridad<Entrada> abierta;                     // Nodos pendientes, ordenados por f(n)

    // La raíz del árbol es el estado inicial.
    const int h0 = heuristica.calcular(inicio, meta);
    arbol.push_back(Nodo{inicio, 0, h0, -1, -1, 0});
    mejorCosto[inicio.clave()] = 0;
    abierta.insertar(Entrada{h0, h0, 0});

    int indiceMeta = -1;
    while (!abierta.vacia()) {
        // 1. Selección: sacar el nodo con menor f(n).
        const Entrada entrada = abierta.extraerMinimo();
        const Nodo actual = arbol[entrada.indice];      // Copia: el arreglo puede crecer

        // Descartar entradas obsoletas (ya se encontró un camino más corto a ese estado).
        if (actual.g > mejorCosto[actual.estado.clave()]) continue;

        // ¿Es la meta? Con una heurística consistente, el primer hallazgo es óptimo.
        if (actual.estado == meta) {
            indiceMeta = entrada.indice;
            break;
        }

        // Altura del árbol controlada: no se expande más allá del límite.
        if (profundidadMaxima >= 0 && actual.g >= profundidadMaxima) continue;
        if (static_cast<int>(arbol.size()) >= maxNodos) break;

        // 2. Expansión: generar un sucesor por cada movimiento legal.
        ++resultado.nodosExpandidos;
        for (int celda : actual.estado.movimientosLegales()) {
            Tablero sucesor = actual.estado;
            sucesor.mover(celda);
            const int g = actual.g + 1;

            auto encontrado = mejorCosto.find(sucesor.clave());
            if (encontrado != mejorCosto.end() && encontrado->second <= g) continue;
            mejorCosto[sucesor.clave()] = g;

            // 3. Calcular f(n) = g(n) + h(n) y encolar el nuevo nodo.
            const int h = heuristica.calcular(sucesor, meta);
            arbol.push_back(Nodo{sucesor, g, h, entrada.indice, celda, actual.estado.obtener(celda)});
            abierta.insertar(Entrada{g + h, h, static_cast<int>(arbol.size()) - 1});
        }
    }

    resultado.nodosGenerados = static_cast<int>(arbol.size());
    int indiceFinal = indiceMeta;

    if (indiceMeta >= 0) {
        resultado.solucionCompleta = true;
    } else {
        // No se alcanzó la meta dentro de los límites: elegir el nodo más prometedor del árbol.
        int mejor = -1;
        for (int i = 1; i < static_cast<int>(arbol.size()); ++i) {
            const Nodo& nodo = arbol[i];
            if (nodo.g > mejorCosto[nodo.estado.clave()]) continue;   // Nodo obsoleto
            if (mejor < 0 ||
                nodo.g + nodo.h < arbol[mejor].g + arbol[mejor].h ||
                (nodo.g + nodo.h == arbol[mejor].g + arbol[mejor].h && nodo.h < arbol[mejor].h))
                mejor = i;
        }
        indiceFinal = mejor;
    }

    if (indiceFinal >= 0) reconstruir(arbol, indiceFinal, resultado);

    const auto tiempoFinal = std::chrono::steady_clock::now();
    resultado.milisegundos = std::chrono::duration<double, std::milli>(tiempoFinal - tiempoInicial).count();
    return resultado;
}

// Sigue los enlaces "padre" desde el nodo final hasta la raíz usando una pila,
// de modo que al desapilar los pasos salen en el orden correcto (de la raíz hacia el final).
void AEstrella::reconstruir(const std::vector<Nodo>& arbol, int indiceFinal, ResultadoBusqueda& resultado) const {
    Pila<int> pila;
    for (int i = indiceFinal; i != -1; i = arbol[i].padre) pila.apilar(i);

    resultado.traza.push_back(arbol[pila.tope()].estado);    // La raíz es el estado inicial
    pila.desapilar();
    while (!pila.vacia()) {
        const Nodo& nodo = arbol[pila.desapilar()];
        resultado.pasos.push_back(PasoSolucion{nodo.pieza, nodo.celda});
        resultado.traza.push_back(nodo.estado);
    }
}
