#ifndef INTERFAZ_H
#define INTERFAZ_H

#include <string>
#include <vector>

#include "raylib.h"
#include "Tablero.h"

// Paleta de colores del juego (tema azul oscuro: fondo azul marino, líneas y acentos azules).
// Son constantes de la clase, no variables globales.
class Tema {
public:
    // Fondo y tablero
    static constexpr Color Fondo = {10, 22, 48, 255};             // Fondo azul marino de las pantallas
    static constexpr Color FondoSuperior = {16, 34, 72, 255};     // Degradado del fondo: parte alta
    static constexpr Color FondoInferior = {7, 16, 38, 255};      // Degradado del fondo: parte baja
    static constexpr Color Casilla = {20, 40, 82, 255};           // Casilla con número del tablero
    static constexpr Color Hueco = {5, 12, 30, 255};              // Casilla vacía del tablero
    static constexpr Color Seleccion = {37, 99, 235, 255};        // Casilla seleccionada o sugerida
    static constexpr Color Linea = {74, 124, 210, 255};           // Líneas de la cuadrícula y contornos

    // Texto
    static constexpr Color Texto = {232, 240, 255, 255};          // Texto principal (casi blanco azulado)
    static constexpr Color TextoTenue = {128, 150, 190, 255};     // Texto secundario o deshabilitado
    static constexpr Color Error = {255, 120, 120, 255};          // Mensajes de error
    static constexpr Color Exito = {94, 220, 150, 255};           // Mensajes de éxito

    // Botones
    static constexpr Color BotonFondo = {22, 48, 98, 255};        // Relleno en reposo
    static constexpr Color BotonBorde = {74, 124, 210, 255};      // Contorno en reposo
    static constexpr Color Sobre = {37, 84, 165, 255};            // Relleno bajo el cursor
    static constexpr Color SobreBorde = {140, 190, 255, 255};     // Contorno bajo el cursor
    static constexpr Color Pulsado = {16, 36, 78, 255};           // Relleno mientras se mantiene el clic
    static constexpr Color BotonSombra = {3, 8, 22, 255};         // Sombra inferior del botón
    static constexpr Color BotonResplandor = {59, 130, 246, 70};  // Halo suave al pasar el cursor
    static constexpr Color Deshabilitado = {14, 28, 58, 255};     // Relleno del botón deshabilitado
    static constexpr Color DeshabilitadoBorde = {44, 66, 108, 255};
};

// Utilidades de dibujo de texto y figuras (métodos estáticos de una clase).
class Dibujo {
public:
    // Busca una fuente TTF en el proyecto o en el sistema; si no hay, usa la de raylib.
    // Devuelve true si se cargó una fuente propia (que luego debe descargarse).
    static bool cargarFuente(Font& fuente);

    // Separación entre letras para un tamaño de texto dado.
    static float espaciado(float tamano);

    // Dibuja texto (puede tener varias líneas con '\n') con su esquina superior izquierda en (x, y).
    static void texto(const Font& fuente, const std::string& contenido, float tamano, Color color,
                      float x, float y, float interlineado = 1.3f);

    // Igual que texto(), pero cada línea queda centrada horizontalmente respecto a centroX.
    static void textoCentrado(const Font& fuente, const std::string& contenido, float tamano, Color color,
                              float centroX, float y, float interlineado = 1.3f);

    // Dibuja un rectángulo con relleno y contorno de líneas delgadas.
    static void recuadro(Rectangle area, Color relleno, float grosor, Color linea);

    // Igual que recuadro(), pero con las esquinas redondeadas.
    // 'redondez' va de 0 (esquinas rectas) a 1 (extremos totalmente redondos).
    static void recuadroRedondeado(Rectangle area, Color relleno, float grosor, Color linea,
                                   float redondez = 0.35f);

private:
    // Divide un texto en líneas usando '\n' como separador.
    static std::vector<std::string> separarLineas(const std::string& texto);
};

// Utilidades para dar formato a datos que se muestran en pantalla.
class Formato {
public:
    // Convierte segundos a texto con formato m:ss.
    static std::string tiempo(int segundos);

    // Dirección (ARRIBA, ABAJO...) en la que se desliza una pieza de una celda a otra.
    static std::string direccion(int celdaOrigen, int celdaDestino);
};

// Botón de esquinas redondeadas con sombra; se ilumina al pasar el cursor y se hunde al pulsarlo.
class Boton {
public:
    Boton(const Font& fuente, const std::string& etiqueta, float x, float y,
          float ancho, float alto, float tamano = 18.f);

    // Cambia el texto del botón.
    void setEtiqueta(const std::string& nuevaEtiqueta) { etiqueta = nuevaEtiqueta; }

    // Habilita o deshabilita el botón (deshabilitado no responde a clics).
    void setHabilitado(bool valor) { habilitado = valor; }

    // Indica si el punto está sobre el botón y este está habilitado.
    bool contiene(Vector2 punto) const;

    // Dibuja el botón; 'cursor' es la posición del ratón para sombrearlo.
    void dibujar(Vector2 cursor) const;

private:
    const Font& fuente;                                // Fuente compartida de la aplicación
    Rectangle area;                                    // Posición y tamaño
    std::string etiqueta;                              // Texto mostrado
    float tamano;                                      // Tamaño del texto
    bool habilitado;
};

// Dibuja un tablero 3x3 con líneas delgadas y anima el deslizamiento de la última pieza movida.
class TableroVisual {
public:
    TableroVisual(const Font& fuente, float x, float y, float tamano);

    // 'resaltada' y 'seleccionada' pintan una celda de azul intenso (-1 = ninguna).
    void dibujar(const Tablero& tablero, int resaltada = -1, int seleccionada = -1) const;

    // Devuelve la celda bajo el punto, o -1 si el punto queda fuera del tablero.
    int celdaEn(Vector2 punto) const;

    // Inicia la animación de una pieza que se desplaza de una celda a otra.
    void animar(int pieza, int celdaDesde, int celdaHasta);

    // Avanza la animación 'dt' segundos.
    void actualizar(float dt);

    // Cancela la animación en curso (por ejemplo, al cambiar el tablero por completo).
    void detener() { progreso = 1.f; }

private:
    const Font& fuente;
    float x, y, tamano;                                // Posición de la esquina superior izquierda y lado
    int piezaAnimada;                                  // Valor de la pieza que se está animando
    int desde, hasta;                                  // Celdas de origen y destino de la animación
    float progreso;                                    // 0 a 1 (1 = sin animación en curso)

    // Esquina superior izquierda de una celda.
    Vector2 posicionCelda(int celda) const;
};

#endif
