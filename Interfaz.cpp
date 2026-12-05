#include "Interfaz.h"

#include <algorithm>
#include <sstream>

// ============================== Dibujo ==============================

// Busca una fuente TTF en varias rutas; carga solo los caracteres que usa el juego
// (ASCII y Latin-1: acentos y ñ). Si no encuentra ninguna, usa la fuente integrada de raylib.
bool Dibujo::cargarFuente(Font& fuente) {
    const char* rutas[] = {
        "assets/fuente.ttf", "fuente.ttf",                                            // Fuente propia (opcional)
        "C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf",                 // Windows
        "/System/Library/Fonts/Supplemental/Arial.ttf", "/Library/Fonts/Arial.ttf",   // macOS
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",                            // Linux
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/dejavu/DejaVuSans.ttf"
    };

    // Lista de caracteres que se cargarán en la fuente.
    int codigos[(126 - 32 + 1) + (255 - 160 + 1)];
    int cantidad = 0;
    for (int c = 32; c <= 126; ++c) codigos[cantidad++] = c;
    for (int c = 160; c <= 255; ++c) codigos[cantidad++] = c;

    for (const char* ruta : rutas) {
        if (!FileExists(ruta)) continue;
        Font cargada = LoadFontEx(ruta, 48, codigos, cantidad);
        if (cargada.texture.id > 0) {
            SetTextureFilter(cargada.texture, TEXTURE_FILTER_BILINEAR);   // Bordes suaves al escalar
            fuente = cargada;
            return true;
        }
    }
    fuente = GetFontDefault();
    return false;
}

// Separación entre letras proporcional al tamaño (se ve aireado, como en mayúsculas finas).
float Dibujo::espaciado(float tamano) { return tamano / 10.f; }

// Divide un texto en líneas.
std::vector<std::string> Dibujo::separarLineas(const std::string& texto) {
    std::vector<std::string> lineas;
    std::string actual;
    for (char c : texto) {
        if (c == '\n') {
            lineas.push_back(actual);
            actual.clear();
        } else {
            actual += c;
        }
    }
    lineas.push_back(actual);
    return lineas;
}

// Dibuja cada línea del texto una debajo de otra, alineadas a la izquierda.
void Dibujo::texto(const Font& fuente, const std::string& contenido, float tamano, Color color,
                   float x, float y, float interlineado) {
    float posY = y;
    for (const std::string& linea : separarLineas(contenido)) {
        DrawTextEx(fuente, linea.c_str(), Vector2{x, posY}, tamano, espaciado(tamano), color);
        posY += tamano * interlineado;
    }
}

// Dibuja cada línea centrada respecto a centroX (se mide el ancho de cada una).
void Dibujo::textoCentrado(const Font& fuente, const std::string& contenido, float tamano, Color color,
                           float centroX, float y, float interlineado) {
    float posY = y;
    for (const std::string& linea : separarLineas(contenido)) {
        const float ancho = MeasureTextEx(fuente, linea.c_str(), tamano, espaciado(tamano)).x;
        DrawTextEx(fuente, linea.c_str(), Vector2{centroX - ancho / 2.f, posY}, tamano, espaciado(tamano), color);
        posY += tamano * interlineado;
    }
}

// Rellena el rectángulo y le dibuja encima un contorno delgado.
void Dibujo::recuadro(Rectangle area, Color relleno, float grosor, Color linea) {
    DrawRectangleRec(area, relleno);
    DrawRectangleLinesEx(area, grosor, linea);
}

// Rectángulo redondeado con contorno: primero se pinta una forma del color del contorno y encima
// otra, más pequeña, del color de relleno (así funciona igual en cualquier versión de raylib).
void Dibujo::recuadroRedondeado(Rectangle area, Color relleno, float grosor, Color linea, float redondez) {
    const int segmentos = 12;
    DrawRectangleRounded(area, redondez, segmentos, linea);

    const Rectangle interior{area.x + grosor, area.y + grosor,
                             area.width - 2.f * grosor, area.height - 2.f * grosor};
    // El radio interior es el exterior menos el grosor, para que las esquinas queden concéntricas.
    const float radioExterior = std::min(area.width, area.height) * redondez / 2.f;
    const float redondezInterior = std::max(0.f, 2.f * (radioExterior - grosor) / std::min(interior.width, interior.height));
    DrawRectangleRounded(interior, redondezInterior, segmentos, relleno);
}

// ============================== Formato ==============================

// Convierte una cantidad de segundos a texto "m:ss".
std::string Formato::tiempo(int segundos) {
    std::ostringstream ss;
    ss << segundos / 60 << ":" << (segundos % 60 < 10 ? "0" : "") << segundos % 60;
    return ss.str();
}

// Deduce la dirección del movimiento a partir de la diferencia entre los índices de las celdas.
std::string Formato::direccion(int celdaOrigen, int celdaDestino) {
    const int diferencia = celdaDestino - celdaOrigen;
    if (diferencia == -Tablero::LADO) return "ARRIBA";
    if (diferencia == Tablero::LADO) return "ABAJO";
    if (diferencia == -1) return "A LA IZQUIERDA";
    return "A LA DERECHA";
}

// =============================== Boton ===============================

// Guarda la fuente, el área y el texto del botón; nace habilitado.
Boton::Boton(const Font& fuenteUsada, const std::string& textoEtiqueta, float x, float y,
             float ancho, float alto, float tamanoTexto)
    : fuente(fuenteUsada), area{x, y, ancho, alto}, etiqueta(textoEtiqueta),
      tamano(tamanoTexto), habilitado(true) {}

// Comprueba si el punto cae dentro del rectángulo (solo si el botón está habilitado).
bool Boton::contiene(Vector2 punto) const {
    return habilitado && CheckCollisionPointRec(punto, area);
}

// Dibuja la sombra, el halo (al pasar el cursor), el cuerpo redondeado y la etiqueta centrada.
// Estados: reposo, cursor encima (más claro y con halo), pulsado (se hunde 2 px) y deshabilitado (apagado).
void Boton::dibujar(Vector2 cursor) const {
    const bool encima = habilitado && CheckCollisionPointRec(cursor, area);
    const bool pulsado = encima && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    const float redondez = 0.4f;
    const float hundimiento = pulsado ? 2.f : 0.f;

    if (habilitado) {
        // Halo suave alrededor del botón cuando el cursor está encima.
        if (encima && !pulsado) {
            const float margen = 4.f;
            DrawRectangleRounded(Rectangle{area.x - margen, area.y - margen,
                                           area.width + 2.f * margen, area.height + 2.f * margen},
                                 redondez, 12, Tema::BotonResplandor);
        }
        // Sombra inferior (desaparece al pulsar porque el botón baja hasta ella).
        if (!pulsado) {
            DrawRectangleRounded(Rectangle{area.x, area.y + 3.f, area.width, area.height},
                                 redondez, 12, Tema::BotonSombra);
        }
    }

    Color relleno = Tema::BotonFondo, borde = Tema::BotonBorde, colorTexto = Tema::Texto;
    if (!habilitado) {
        relleno = Tema::Deshabilitado;
        borde = Tema::DeshabilitadoBorde;
        colorTexto = Tema::TextoTenue;
    } else if (pulsado) {
        relleno = Tema::Pulsado;
        borde = Tema::SobreBorde;
    } else if (encima) {
        relleno = Tema::Sobre;
        borde = Tema::SobreBorde;
    }

    Dibujo::recuadroRedondeado(Rectangle{area.x, area.y + hundimiento, area.width, area.height},
                               relleno, 2.f, borde, redondez);
    Dibujo::textoCentrado(fuente, etiqueta, tamano, colorTexto,
                          area.x + area.width / 2.f, area.y + hundimiento + (area.height - tamano) / 2.f - 1.f);
}

// ============================ TableroVisual ============================

// Guarda la posición y el tamaño del tablero; no hay animación en curso al inicio.
TableroVisual::TableroVisual(const Font& fuenteUsada, float posX, float posY, float lado)
    : fuente(fuenteUsada), x(posX), y(posY), tamano(lado),
      piezaAnimada(0), desde(0), hasta(0), progreso(1.f) {}

// Calcula la esquina superior izquierda de una celda a partir de su fila y columna.
Vector2 TableroVisual::posicionCelda(int celda) const {
    const float lado = tamano / Tablero::LADO;
    return Vector2{x + Tablero::columnaDe(celda) * lado, y + Tablero::filaDe(celda) * lado};
}

// Convierte una coordenada de pantalla en el índice de celda (0 a 8), o -1 si está fuera.
int TableroVisual::celdaEn(Vector2 punto) const {
    if (punto.x < x || punto.y < y || punto.x >= x + tamano || punto.y >= y + tamano) return -1;
    const float lado = tamano / Tablero::LADO;
    const int columna = static_cast<int>((punto.x - x) / lado);
    const int fila = static_cast<int>((punto.y - y) / lado);
    return fila * Tablero::LADO + columna;
}

// Registra la pieza y las celdas de la animación y reinicia su progreso.
void TableroVisual::animar(int pieza, int celdaDesde, int celdaHasta) {
    piezaAnimada = pieza;
    desde = celdaDesde;
    hasta = celdaHasta;
    progreso = 0.f;
}

// Hace avanzar la animación; dura 0.15 segundos.
void TableroVisual::actualizar(float dt) {
    if (progreso < 1.f) progreso = std::min(1.f, progreso + dt / 0.15f);
}

// Dibuja el tablero en tres capas: fondo de celdas, líneas de la cuadrícula y números.
void TableroVisual::dibujar(const Tablero& tablero, int resaltada, int seleccionada) const {
    const float lado = tamano / Tablero::LADO;

    // 1. Fondo de cada celda: azul muy oscuro para el hueco, azul intenso para la seleccionada o sugerida.
    //    Mientras una pieza se desliza, el hueco oscuro se queda donde estaba el hueco antes del movimiento
    //    (la pieza entra deslizándose a él) y cambia de lugar al terminar la animación.
    for (int i = 0; i < Tablero::TOTAL; ++i) {
        const Vector2 p = posicionCelda(i);
        bool esHueco = (tablero.obtener(i) == 0);
        if (progreso < 1.f) {
            if (i == desde) esHueco = false;
            if (i == hasta) esHueco = true;
        }
        Color relleno = Tema::Casilla;
        if (esHueco) relleno = Tema::Hueco;
        if (i == resaltada || i == seleccionada) relleno = Tema::Seleccion;
        DrawRectangleRec(Rectangle{p.x, p.y, lado, lado}, relleno);
    }

    // 2. Cuadrícula: borde exterior y dos líneas internas en cada dirección.
    DrawRectangleLinesEx(Rectangle{x, y, tamano, tamano}, 2.f, Tema::Linea);
    for (int k = 1; k < Tablero::LADO; ++k) {
        DrawLineEx(Vector2{x + k * lado, y}, Vector2{x + k * lado, y + tamano}, 1.f, Tema::Linea);
        DrawLineEx(Vector2{x, y + k * lado}, Vector2{x + tamano, y + k * lado}, 1.f, Tema::Linea);
    }

    // 3. Números de las piezas, centrados en su celda (o interpolados si se están animando).
    const float tamanoNumero = lado * 0.3f;
    for (int i = 0; i < Tablero::TOTAL; ++i) {
        const int valor = tablero.obtener(i);
        if (valor == 0) continue;

        Vector2 posicion = posicionCelda(i);
        if (valor == piezaAnimada && progreso < 1.f) {
            const float t = progreso * progreso * (3.f - 2.f * progreso);   // Aceleración suave
            const Vector2 a = posicionCelda(desde), b = posicionCelda(hasta);
            posicion = Vector2{a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t};
        }

        const std::string numero = std::to_string(valor);
        const float ancho = MeasureTextEx(fuente, numero.c_str(), tamanoNumero, Dibujo::espaciado(tamanoNumero)).x;
        DrawTextEx(fuente, numero.c_str(),
                   Vector2{posicion.x + lado / 2.f - ancho / 2.f, posicion.y + lado / 2.f - tamanoNumero / 2.f},
                   tamanoNumero, Dibujo::espaciado(tamanoNumero), Tema::Texto);
    }
}
