#ifndef PANTALLAS_H
#define PANTALLAS_H

#include <memory>
#include <string>
#include <vector>

#include "AEstrella.h"
#include "Aplicacion.h"
#include "Heuristica.h"
#include "Interfaz.h"
#include "Nivel.h"
#include "Pila.h"
#include "Tablero.h"

// ----------------------------------------------------------------------------
// Menú principal: acceso a cada parte del programa.
// ----------------------------------------------------------------------------
class PantallaMenu : public Pantalla {
public:
    explicit PantallaMenu(Aplicacion& aplicacion);
    void alHacerClic(Vector2 punto) override;
    void actualizar(float dt) override;
    void dibujar() override;

private:
    Boton botonManual, botonInteligente, botonPuntuaciones, botonSalir;
};

// ----------------------------------------------------------------------------
// Captura del alias y elección del nivel antes de jugar en modo manual.
// ----------------------------------------------------------------------------
class PantallaAlias : public Pantalla {
public:
    explicit PantallaAlias(Aplicacion& aplicacion);
    void alHacerClic(Vector2 punto) override;
    void alPulsarTecla(int tecla) override;
    void alEscribirCaracter(int caracter) override;
    void actualizar(float dt) override;
    void dibujar() override;

private:
    Boton botonFacil, botonDificil, botonRegresar;
    std::unique_ptr<Nivel> nivelFacil, nivelDificil;   // Para mostrar las reglas de cada nivel
    std::string mensaje;                               // Mensaje de validación del alias
    float tiempo;                                      // Para parpadear el cursor de escritura

    void iniciarPartida(int numeroNivel);
};

// ----------------------------------------------------------------------------
// Modo manual: el jugador desliza las piezas con el ratón; puede pedir sugerencias.
// ----------------------------------------------------------------------------
class PantallaManual : public Pantalla {
public:
    PantallaManual(Aplicacion& aplicacion, int numeroNivel);
    void alHacerClic(Vector2 punto) override;
    void alPulsarTecla(int tecla) override;
    void actualizar(float dt) override;
    void dibujar() override;

private:
    enum class Estado { Jugando, Ganado, Perdido };

    std::unique_ptr<Nivel> nivel;                      // Reglas del nivel elegido (polimorfismo)
    Tablero tablero, meta;                             // Estado actual y meta clásica
    DistanciaManhattan manhattan;                      // Heurística usada para sugerir
    TableroVisual vista;
    Boton botonNuevo, botonSugerir, botonDeshacer, botonRegresar;
    Pila<int> historial;                               // Pila de movimientos para poder deshacer
    Estado estado;
    int movimientos, sugerenciasUsadas, celdaSugerida;
    float tiempo;                                      // Segundos transcurridos en la partida
    std::string mensaje;
    Color colorMensaje;

    void nuevoJuego();
    void intentarMover(int celda);
    void sugerirMovimiento();
    void deshacer();
    void terminarPartida(bool gano);
};

// ----------------------------------------------------------------------------
// Modo inteligente: el jugador elige inicio y meta, A* calcula la solución
// y se reproduce paso a paso.
// ----------------------------------------------------------------------------
class PantallaInteligente : public Pantalla {
public:
    explicit PantallaInteligente(Aplicacion& aplicacion);
    void alHacerClic(Vector2 punto) override;
    void alPulsarTecla(int tecla) override;
    void actualizar(float dt) override;
    void dibujar() override;

private:
    enum class Modo { Edicion, Reproduccion };

    Modo modo;
    Tablero inicio, meta;
    DistanciaManhattan manhattan;
    PiezasMalColocadas malColocadas;
    const Heuristica* heuristica;                      // Heurística elegida (polimorfismo)
    TableroVisual vistaInicio, vistaMeta;
    Boton botonAleatorio, botonHeuristica, botonResolver, botonRegresar;
    Boton botonEditar, botonRepetir, botonRegresarSolucion;
    int tableroSeleccionado, celdaSeleccionada;        // Selección del editor (0 = inicio, 1 = meta)
    ResultadoBusqueda resultado;                       // Solución calculada por A*
    int paso;                                          // Movimientos ya mostrados
    bool reproduciendo;
    float acumulado;                                   // Tiempo desde el último paso automático
    std::string mensaje;
    Color colorMensaje;

    void resolver();
    void avanzar();
    void retroceder();
    void seleccionarOIntercambiar(int tablero, int celda);
    void dibujarEdicion();
    void dibujarReproduccion();
};

// ----------------------------------------------------------------------------
// Reporte de puntuaciones ordenado de mayor a menor, con paginación.
// ----------------------------------------------------------------------------
class PantallaPuntuaciones : public Pantalla {
public:
    explicit PantallaPuntuaciones(Aplicacion& aplicacion);
    void alHacerClic(Vector2 punto) override;
    void alPulsarTecla(int tecla) override;
    void actualizar(float dt) override;
    void dibujar() override;

private:
    static constexpr int FILAS_POR_PAGINA = 10;

    Boton botonAnterior, botonSiguiente, botonRegresar;
    std::vector<RegistroJugador> reporte;              // Jugadores ordenados por puntos
    int pagina;                                        // Página mostrada (empieza en 0)

    int totalPaginas() const;
};

#endif
