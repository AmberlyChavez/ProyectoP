#include "Tablero.h"

#include <algorithm>
#include <cstdlib>
#include <numeric>

// Constructor por defecto: deja el tablero en la configuración meta clásica.
Tablero::Tablero() {
    for (int i = 0; i < TOTAL - 1; ++i) celdas[i] = i + 1;
    celdas[TOTAL - 1] = 0;
}

// Constructor con valores explícitos (se asume una permutación válida de 0..8).
Tablero::Tablero(const std::array<int, TOTAL>& valores) : celdas(valores) {}

// Devuelve el valor de la celda indicada (0 es el hueco).
int Tablero::obtener(int indice) const { return celdas[indice]; }

// Busca la celda que contiene el 0.
int Tablero::indiceHueco() const {
    for (int i = 0; i < TOTAL; ++i)
        if (celdas[i] == 0) return i;
    return -1;
}

// Una pieza se puede mover si es vecina (arriba, abajo, izquierda o derecha) del hueco.
bool Tablero::puedeMover(int indice) const {
    if (indice < 0 || indice >= TOTAL) return false;
    int hueco = indiceHueco();
    if (indice == hueco) return false;
    int distancia = std::abs(filaDe(indice) - filaDe(hueco)) + std::abs(columnaDe(indice) - columnaDe(hueco));
    return distancia == 1;
}

// Devuelve las celdas de todas las piezas que pueden deslizarse al hueco (2 a 4 opciones).
std::vector<int> Tablero::movimientosLegales() const {
    std::vector<int> legales;
    for (int i = 0; i < TOTAL; ++i)
        if (puedeMover(i)) legales.push_back(i);
    return legales;
}

// Codifica el tablero en un entero de 64 bits (4 bits por celda).
unsigned long long Tablero::clave() const {
    unsigned long long k = 0;
    for (int valor : celdas) k = (k << 4) | static_cast<unsigned long long>(valor);
    return k;
}

// Desliza la pieza al hueco si el movimiento es legal; devuelve si se realizó.
bool Tablero::mover(int indice) {
    if (!puedeMover(indice)) return false;
    std::swap(celdas[indice], celdas[indiceHueco()]);
    return true;
}

// Intercambia el contenido de dos celdas (la usa el editor del modo inteligente).
void Tablero::intercambiar(int a, int b) { std::swap(celdas[a], celdas[b]); }

// Cuenta los pares de piezas (sin contar el hueco) que están en orden inverso.
int Tablero::contarInversiones() const {
    int inversiones = 0;
    for (int i = 0; i < TOTAL; ++i)
        for (int j = i + 1; j < TOTAL; ++j)
            if (celdas[i] != 0 && celdas[j] != 0 && celdas[i] > celdas[j]) ++inversiones;
    return inversiones;
}

// En un tablero de ancho impar, dos configuraciones son alcanzables entre sí
// si y solo si el número de inversiones de ambas tiene la misma paridad.
bool Tablero::esResoluble(const Tablero& meta) const {
    return contarInversiones() % 2 == meta.contarInversiones() % 2;
}

// Mezcla "caminando" desde la meta sin deshacer el movimiento anterior.
Tablero Tablero::generarPorMovimientos(const Tablero& meta, int pasos, std::mt19937& rng) {
    if (pasos < 1) pasos = 1;
    Tablero resultado = meta;
    do {
        resultado = meta;
        int huecoAnterior = -1;                         // Evita regresar de inmediato al estado previo
        for (int i = 0; i < pasos; ++i) {
            std::vector<int> opciones;
            for (int celda : resultado.movimientosLegales())
                if (celda != huecoAnterior) opciones.push_back(celda);
            std::uniform_int_distribution<int> dado(0, static_cast<int>(opciones.size()) - 1);
            int elegida = opciones[dado(rng)];
            huecoAnterior = resultado.indiceHueco();
            resultado.mover(elegida);
        }
    } while (resultado == meta);                        // Por si la caminata regresó a la meta
    return resultado;
}

// Baraja las 9 celdas hasta obtener una configuración distinta de la meta y con solución.
Tablero Tablero::generarAleatorio(const Tablero& meta, std::mt19937& rng) {
    std::array<int, TOTAL> valores;
    std::iota(valores.begin(), valores.end(), 0);
    Tablero candidato;
    do {
        std::shuffle(valores.begin(), valores.end(), rng);
        candidato = Tablero(valores);
    } while (!candidato.esResoluble(meta) || candidato == meta);
    return candidato;
}
