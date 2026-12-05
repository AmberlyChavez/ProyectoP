#ifndef COLAPRIORIDAD_H
#define COLAPRIORIDAD_H

#include <cstddef>
#include <utility>
#include <vector>

// Cola de prioridad implementada como montículo binario mínimo (min-heap)
// sobre un arreglo dinámico. El elemento "menor" (según operator<) sale primero.
// Inserción y extracción cuestan O(log n).
template <typename T>
class ColaPrioridad {
public:
    bool vacia() const { return datos.empty(); }
    std::size_t tamano() const { return datos.size(); }

    // Agrega el elemento al final y lo "sube" hasta su lugar.
    void insertar(const T& elemento) {
        datos.push_back(elemento);
        subir(datos.size() - 1);
    }

    // Retira y devuelve el elemento mínimo (la cola no debe estar vacía).
    T extraerMinimo() {
        T minimo = datos.front();
        datos.front() = datos.back();
        datos.pop_back();
        if (!datos.empty()) bajar(0);
        return minimo;
    }

private:
    std::vector<T> datos;                               // Montículo almacenado por niveles

    // Intercambia con el padre mientras el elemento sea menor que él.
    void subir(std::size_t i) {
        while (i > 0) {
            std::size_t padre = (i - 1) / 2;
            if (!(datos[i] < datos[padre])) break;
            std::swap(datos[i], datos[padre]);
            i = padre;
        }
    }

    // Intercambia con el hijo menor mientras alguno de los hijos sea menor.
    void bajar(std::size_t i) {
        const std::size_t n = datos.size();
        while (true) {
            std::size_t izquierdo = 2 * i + 1, derecho = izquierdo + 1, menor = i;
            if (izquierdo < n && datos[izquierdo] < datos[menor]) menor = izquierdo;
            if (derecho < n && datos[derecho] < datos[menor]) menor = derecho;
            if (menor == i) break;
            std::swap(datos[i], datos[menor]);
            i = menor;
        }
    }
};

#endif
