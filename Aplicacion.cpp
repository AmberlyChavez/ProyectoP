#include "Aplicacion.h"

#include <chrono>

#include "Interfaz.h"
#include "Pantallas.h"

// Crea la ventana, carga la fuente y lee el archivo de puntuaciones.
Aplicacion::Aplicacion()
    : alias(""),
      fuente_(), fuentePropia(false), cerrando(false),
      puntuaciones_("puntuaciones.txt"),
      generador_(static_cast<unsigned int>(std::chrono::steady_clock::now().time_since_epoch().count())) {
    SetTraceLogLevel(LOG_WARNING);                     // Menos mensajes en la consola
    InitWindow(960, 640, "Puzzle-8");
    SetExitKey(KEY_NULL);                              // Escape no cierra la ventana (regresa al menú)
    SetTargetFPS(60);
    fuentePropia = Dibujo::cargarFuente(fuente_);
    puntuaciones_.cargar();
}

// Libera las pantallas y la fuente antes de cerrar la ventana.
Aplicacion::~Aplicacion() {
    actual.reset();
    siguiente.reset();
    if (fuentePropia) UnloadFont(fuente_);
    CloseWindow();
}

// Deja la nueva pantalla en espera; se activa al final del cuadro para no destruir
// una pantalla mientras ejecuta uno de sus propios métodos.
void Aplicacion::cambiarPantalla(std::unique_ptr<Pantalla> nueva) { siguiente = std::move(nueva); }

// Ciclo principal: lee la entrada, actualiza, dibuja y cambia de pantalla si se pidió.
void Aplicacion::ejecutar() {
    cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaMenu(*this)));
    actual = std::move(siguiente);

    while (!WindowShouldClose() && !cerrando) {
        // Clic izquierdo del ratón.
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) actual->alHacerClic(GetMousePosition());

        // Teclas pulsadas en este cuadro (Escape, flechas, Borrar...).
        int tecla = GetKeyPressed();
        while (tecla != 0) {
            actual->alPulsarTecla(tecla);
            tecla = GetKeyPressed();
        }

        // Caracteres escritos en este cuadro (para el alias).
        int caracter = GetCharPressed();
        while (caracter != 0) {
            actual->alEscribirCaracter(caracter);
            caracter = GetCharPressed();
        }

        actual->actualizar(GetFrameTime());

        BeginDrawing();
        ClearBackground(Tema::Fondo);
        DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), Tema::FondoSuperior, Tema::FondoInferior);
        actual->dibujar();
        EndDrawing();

        if (siguiente) actual = std::move(siguiente);
    }
}
