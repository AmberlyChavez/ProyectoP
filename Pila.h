#ifndef PILA_H
#define PILA_H

// Pila (estructura LIFO: el último en entrar es el primero en salir) implementada
// con nodos enlazados dinámicos. Apilar, desapilar y consultar el tope cuestan O(1).
template <typename T>
class Pila {
public:
    // Crea una pila vacía.
    Pila() : cima(nullptr), cantidad(0) {}

    // Libera todos los nodos al destruir la pila.
    ~Pila() { vaciar(); }

    // Se prohíbe copiar la pila (evita liberar dos veces los mismos nodos).
    Pila(const Pila&) = delete;
    Pila& operator=(const Pila&) = delete;

    // Agrega un elemento en la cima de la pila.
    void apilar(const T& elemento) {
        cima = new Nodo{elemento, cima};
        ++cantidad;
    }

    // Retira y devuelve el elemento de la cima (la pila no debe estar vacía).
    T desapilar() {
        Nodo* retirado = cima;
        T dato = retirado->dato;
        cima = retirado->siguiente;
        delete retirado;
        --cantidad;
        return dato;
    }

    // Devuelve el elemento de la cima sin retirarlo (la pila no debe estar vacía).
    const T& tope() const { return cima->dato; }

    // Indica si la pila no tiene elementos.
    bool vacia() const { return cima == nullptr; }

    // Devuelve cuántos elementos hay en la pila.
    int tamano() const { return cantidad; }

    // Elimina todos los elementos de la pila.
    void vaciar() {
        while (cima != nullptr) {
            Nodo* siguiente = cima->siguiente;
            delete cima;
            cima = siguiente;
        }
        cantidad = 0;
    }

private:
    // Cada nodo guarda un dato y el enlace al nodo que está debajo de él.
    struct Nodo {
        T dato;
        Nodo* siguiente;
    };

    Nodo* cima;                                        // Nodo superior (nullptr si está vacía)
    int cantidad;                                      // Número de elementos almacenados
};

#endif
