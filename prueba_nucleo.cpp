// Pruebas de consola del núcleo lógico (sin gráficos): resolubilidad, A* y heurísticas.
#include <cstdio>
#include <iostream>

#include "../src/AEstrella.h"
#include "../src/ColaPrioridad.h"
#include "../src/Pila.h"
#include "../src/Puntuaciones.h"

static int fallos = 0;
static void verificar(bool condicion, const std::string& descripcion) {
    std::cout << (condicion ? "[OK]    " : "[FALLO] ") << descripcion << "\n";
    if (!condicion) ++fallos;
}

int main() {
    DistanciaManhattan manhattan;
    PiezasMalColocadas hamming;
    std::mt19937 rng(12345);

    // Ejemplo del enunciado: h(n) = 4 para el estado dado frente a la meta clásica.
    Tablero meta;
    Tablero ejemplo(std::array<int, 9>{1, 3, 6, 4, 2, 5, 7, 8, 0});
    verificar(manhattan.calcular(ejemplo, meta) == 4, "Manhattan del ejemplo del enunciado = 4");

    // Imagen 1: inicio 1 3 _ / 6 2 4 / 8 7 5 -> meta 1 2 3 / 8 _ 4 / 7 6 5 (6 movimientos).
    Tablero inicio1(std::array<int, 9>{1, 3, 0, 6, 2, 4, 8, 7, 5});
    Tablero meta1(std::array<int, 9>{1, 2, 3, 8, 0, 4, 7, 6, 5});
    verificar(inicio1.esResoluble(meta1), "Imagen 1 es resoluble");
    ResultadoBusqueda r1 = AEstrella(manhattan).buscar(inicio1, meta1, -1, 400000);
    verificar(r1.solucionCompleta && r1.pasos.size() == 6, "Imagen 1: A* halla solución de 6 pasos");
    verificar(r1.traza.back() == meta1, "Imagen 1: la traza termina en la meta");

    // Imagen 2: inicio 8 _ 6 / 5 4 7 / 2 3 1 -> meta _ 1 2 / 3 4 5 / 6 7 8.
    Tablero inicio2(std::array<int, 9>{8, 0, 6, 5, 4, 7, 2, 3, 1});
    Tablero meta2(std::array<int, 9>{0, 1, 2, 3, 4, 5, 6, 7, 8});
    verificar(inicio2.esResoluble(meta2), "Imagen 2 es resoluble");
    ResultadoBusqueda r2 = AEstrella(manhattan).buscar(inicio2, meta2, -1, 400000);
    ResultadoBusqueda r2h = AEstrella(hamming).buscar(inicio2, meta2, -1, 400000);
    verificar(r2.solucionCompleta && r2.traza.back() == meta2, "Imagen 2: A* con Manhattan llega a la meta");
    verificar(r2.pasos.size() == r2h.pasos.size(), "Imagen 2: Manhattan y Hamming dan la misma longitud óptima");
    verificar(r2.nodosExpandidos < r2h.nodosExpandidos, "Imagen 2: Manhattan expande menos nodos que Hamming");
    std::cout << "        pasos=" << r2.pasos.size() << " expandidos(Manhattan)=" << r2.nodosExpandidos
              << " expandidos(Hamming)=" << r2h.nodosExpandidos << "\n";

    // Tablero imposible: intercambiar 1 y 2 en la meta clásica.
    Tablero imposible(std::array<int, 9>{2, 1, 3, 4, 5, 6, 7, 8, 0});
    verificar(!imposible.esResoluble(meta), "Intercambiar dos piezas produce un tablero sin solución");

    // Todos los juegos generados deben tener solución y A* debe resolverlos.
    bool todoBien = true;
    int peor = 0;
    for (int i = 0; i < 200; ++i) {
        Tablero t = (i % 2 == 0) ? Tablero::generarAleatorio(meta, rng) : Tablero::generarPorMovimientos(meta, 14, rng);
        ResultadoBusqueda r = AEstrella(manhattan).buscar(t, meta, -1, 400000);
        if (!t.esResoluble(meta) || !r.solucionCompleta || r.traza.back() != meta) todoBien = false;
        if (static_cast<int>(r.pasos.size()) > peor) peor = static_cast<int>(r.pasos.size());
    }
    verificar(todoBien, "200 juegos aleatorios: todos resolubles y resueltos por A*");
    std::cout << "        solución más larga encontrada: " << peor << " pasos\n";

    // Búsqueda con altura limitada: debe devolver una sugerencia aunque no llegue a la meta.
    Tablero lejano = Tablero::generarAleatorio(meta, rng);
    ResultadoBusqueda parcial = AEstrella(manhattan).buscar(lejano, meta, 6, 50000);
    verificar(!parcial.pasos.empty() && lejano.puedeMover(parcial.pasos[0].celda), "Altura limitada: hay una primera jugada legal");

    // Pila propia: orden LIFO, tope, tamaño y vaciado.
    Pila<int> pila;
    for (int v : {1, 2, 3}) pila.apilar(v);
    verificar(pila.tope() == 3 && pila.tamano() == 3, "Pila: el tope es el último elemento apilado");
    verificar(pila.desapilar() == 3 && pila.desapilar() == 2 && pila.tamano() == 1, "Pila: desapila en orden LIFO");
    pila.vaciar();
    verificar(pila.vacia() && pila.tamano() == 0, "Pila: vaciar deja la pila sin elementos");

    // Cola de prioridad: orden correcto.
    ColaPrioridad<int> cola;
    for (int v : {5, 1, 9, 3, 7, 2}) cola.insertar(v);
    bool ordenada = true;
    int anterior = -1;
    while (!cola.vacia()) { int v = cola.extraerMinimo(); if (v < anterior) ordenada = false; anterior = v; }
    verificar(ordenada, "ColaPrioridad extrae los elementos de menor a mayor");

    // Puntuaciones: acumulación por alias (sin distinguir mayúsculas), orden y persistencia en archivo.
    std::remove("prueba_puntuaciones.txt");
    {
        GestorPuntuaciones g("prueba_puntuaciones.txt");
        g.sumarPuntos("Ana", 300);
        g.sumarPuntos("Beto", 500);
        int total = g.sumarPuntos("ana", 400);          // Mismo jugador con otra capitalización
        verificar(total == 700, "Puntos del mismo jugador se acumulan (300 + 400 = 700)");
        verificar(g.reporteOrdenado().size() == 2, "Un jugador repetido no crea un registro nuevo");
        GestorPuntuaciones releido("prueba_puntuaciones.txt");
        releido.cargar();
        std::vector<RegistroJugador> reporte = releido.reporteOrdenado();
        verificar(reporte.size() == 2 && reporte[0].alias == "ANA" && reporte[0].puntos == 700 && reporte[1].puntos == 500,
                  "El archivo se relee y el reporte va de mayor a menor");
        verificar(GestorPuntuaciones::limpiarAlias("  a;b  ") == "AB" && GestorPuntuaciones::limpiarAlias(";;") == "Jugador",
                  "limpiarAlias filtra ';', recorta espacios y pasa a mayúsculas");
    }
    std::remove("prueba_puntuaciones.txt");

    std::cout << (fallos == 0 ? "\nTodas las pruebas pasaron.\n" : "\nHay pruebas fallidas.\n");
    return fallos == 0 ? 0 : 1;
}
