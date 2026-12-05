#include "Pantallas.h"

#include <algorithm>
#include <cctype>
#include <sstream>

// ============================================================================
//                                PantallaMenu
// ============================================================================

// Crea los cuatro botones del menú apilados en el centro de la ventana.
PantallaMenu::PantallaMenu(Aplicacion& aplicacion)
    : Pantalla(aplicacion),
      botonManual(aplicacion.fuente(), "MODO MANUAL", 330, 170, 300, 60, 22),
      botonInteligente(aplicacion.fuente(), "MODO INTELIGENTE", 330, 250, 300, 60, 22),
      botonPuntuaciones(aplicacion.fuente(), "PUNTUACIONES", 330, 330, 300, 60, 22),
      botonSalir(aplicacion.fuente(), "SALIR", 330, 410, 300, 60, 22) {}

// Abre la pantalla correspondiente al botón pulsado.
void PantallaMenu::alHacerClic(Vector2 punto) {
    if (botonManual.contiene(punto)) app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaAlias(app)));
    else if (botonInteligente.contiene(punto)) app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaInteligente(app)));
    else if (botonPuntuaciones.contiene(punto)) app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaPuntuaciones(app)));
    else if (botonSalir.contiene(punto)) app.cerrar();
}

// El menú no tiene lógica que actualizar.
void PantallaMenu::actualizar(float) {}

// Dibuja los botones del menú.
void PantallaMenu::dibujar() {
    const Vector2 cursor = GetMousePosition();
    botonManual.dibujar(cursor);
    botonInteligente.dibujar(cursor);
    botonPuntuaciones.dibujar(cursor);
    botonSalir.dibujar(cursor);
}

// ============================================================================
//                               PantallaAlias
// ============================================================================

// Crea los botones de nivel y las reglas de cada nivel para mostrarlas al pasar el cursor.
PantallaAlias::PantallaAlias(Aplicacion& aplicacion)
    : Pantalla(aplicacion),
      botonFacil(aplicacion.fuente(), "FÁCIL", 120, 560, 200, 44),
      botonDificil(aplicacion.fuente(), "DIFÍCIL", 380, 560, 200, 44),
      botonRegresar(aplicacion.fuente(), "REGRESAR", 640, 560, 200, 44),
      nivelFacil(crearNivel(1)), nivelDificil(crearNivel(2)),
      tiempo(0.f) {}

// Valida el alias y abre la partida manual en el nivel elegido.
void PantallaAlias::iniciarPartida(int numeroNivel) {
    if (app.alias.find_first_not_of(' ') == std::string::npos) {
        mensaje = "ESCRIBE UN ALIAS PARA JUGAR";
        return;
    }
    app.alias = GestorPuntuaciones::limpiarAlias(app.alias);
    app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaManual(app, numeroNivel)));
}

// Maneja los clics de los tres botones.
void PantallaAlias::alHacerClic(Vector2 punto) {
    if (botonFacil.contiene(punto)) iniciarPartida(1);
    else if (botonDificil.contiene(punto)) iniciarPartida(2);
    else if (botonRegresar.contiene(punto)) app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaMenu(app)));
}

// Borrar elimina la última letra del alias; Escape regresa al menú.
void PantallaAlias::alPulsarTecla(int tecla) {
    if (tecla == KEY_BACKSPACE && !app.alias.empty()) app.alias.pop_back();
    else if (tecla == KEY_ESCAPE) app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaMenu(app)));
}

// Agrega al alias el carácter escrito: solo ASCII visible, sin ';', máximo 12 caracteres y en mayúsculas.
void PantallaAlias::alEscribirCaracter(int caracter) {
    if (caracter >= 32 && caracter < 127 && caracter != ';' && app.alias.size() < 12) {
        app.alias += static_cast<char>(std::toupper(caracter));
        mensaje.clear();
    }
}

// Solo avanza el reloj que hace parpadear el cursor.
void PantallaAlias::actualizar(float dt) { tiempo += dt; }

// Dibuja el título, el campo del alias, el mensaje de validación, las reglas del nivel bajo el cursor y los botones.
void PantallaAlias::dibujar() {
    const Font& fuente = app.fuente();
    const Vector2 cursor = GetMousePosition();

    Dibujo::textoCentrado(fuente, "ESCRIBE TU ALIAS", 22, Tema::Texto, 480, 190);
    Dibujo::recuadroRedondeado(Rectangle{330, 235, 300, 40}, Tema::Hueco, 2.f, Tema::Linea, 0.4f);
    const std::string barra = (static_cast<int>(tiempo * 2) % 2 == 0) ? "|" : "";
    Dibujo::textoCentrado(fuente, app.alias + barra, 20, Tema::Texto, 480, 244);
    Dibujo::textoCentrado(fuente, mensaje, 16, Tema::Error, 480, 292);

    // Al pasar el cursor sobre un nivel se muestran sus reglas.
    if (botonFacil.contiene(cursor))
        Dibujo::textoCentrado(fuente, nivelFacil->nombre() + "\n" + nivelFacil->descripcion(), 15, Tema::TextoTenue, 480, 360, 1.5f);
    else if (botonDificil.contiene(cursor))
        Dibujo::textoCentrado(fuente, nivelDificil->nombre() + "\n" + nivelDificil->descripcion(), 15, Tema::TextoTenue, 480, 360, 1.5f);

    botonFacil.dibujar(cursor);
    botonDificil.dibujar(cursor);
    botonRegresar.dibujar(cursor);
}

// ============================================================================
//                               PantallaManual
// ============================================================================

// Crea el nivel, el tablero visual y los botones; empieza un juego nuevo.
PantallaManual::PantallaManual(Aplicacion& aplicacion, int numeroNivel)
    : Pantalla(aplicacion),
      nivel(crearNivel(numeroNivel)),
      vista(aplicacion.fuente(), 170, 110, 390),
      botonNuevo(aplicacion.fuente(), "NUEVO JUEGO", 640, 190, 200, 42),
      botonSugerir(aplicacion.fuente(), "SUGERIR", 640, 245, 200, 42),
      botonDeshacer(aplicacion.fuente(), "DESHACER", 640, 300, 200, 42),
      botonRegresar(aplicacion.fuente(), "REGRESAR", 640, 355, 200, 42),
      estado(Estado::Jugando), movimientos(0), sugerenciasUsadas(0), celdaSugerida(-1), tiempo(0.f),
      colorMensaje(Tema::Texto) {
    nuevoJuego();
}

// Genera un tablero nuevo según las reglas del nivel y reinicia los contadores.
void PantallaManual::nuevoJuego() {
    tablero = nivel->generarJuego(meta, app.generador());
    vista.detener();
    historial.vaciar();
    estado = Estado::Jugando;
    movimientos = sugerenciasUsadas = 0;
    celdaSugerida = -1;
    tiempo = 0.f;
    mensaje.clear();
}

// Mueve la pieza de la celda indicada si está junto al hueco; si no, no hace nada.
void PantallaManual::intentarMover(int celda) {
    if (estado != Estado::Jugando || celda < 0) return;
    const int hueco = tablero.indiceHueco();
    if (!tablero.mover(celda)) return;                 // Movimiento ilegal: se ignora
    historial.apilar(hueco);                           // Guardamos dónde estaba el hueco para poder deshacer
    ++movimientos;
    celdaSugerida = -1;
    vista.animar(tablero.obtener(hueco), celda, hueco);
    mensaje.clear();
    if (tablero == meta) terminarPartida(true);
}

// Pide a A* (con altura limitada según el nivel) la mejor jugada y la marca en el tablero.
void PantallaManual::sugerirMovimiento() {
    if (estado != Estado::Jugando || tablero == meta) return;

    // Respeta el límite de sugerencias del nivel (-1 significa ilimitadas).
    const int permitidas = nivel->sugerenciasPermitidas();
    if (permitidas >= 0 && sugerenciasUsadas >= permitidas) {
        mensaje = "YA NO TE QUEDAN\nSUGERENCIAS";
        colorMensaje = Tema::Error;
        return;
    }

    // Se construye el árbol de estados alcanzables con altura controlada.
    AEstrella buscador(manhattan);
    ResultadoBusqueda sugerencia = buscador.buscar(tablero, meta, nivel->profundidadSugerencia(), 50000);
    if (sugerencia.pasos.empty()) {
        mensaje = "NO HAY SUGERENCIA";
        colorMensaje = Tema::Error;
        return;
    }

    // La jugada sugerida es el primer paso del camino hacia el nodo más cercano a la solución.
    celdaSugerida = sugerencia.pasos[0].celda;
    ++sugerenciasUsadas;
    mensaje = "SUGERENCIA:\nPIEZA " + std::to_string(sugerencia.pasos[0].pieza) + " " +
              Formato::direccion(celdaSugerida, tablero.indiceHueco()) + "\n" +
              (sugerencia.solucionCompleta ? "RUTA ÓPTIMA: " + std::to_string(sugerencia.pasos.size()) + " MOV."
                                           : "MEJOR RUTA PARCIAL");
    colorMensaje = Tema::Texto;
}

// Revierte el último movimiento usando la pila. Cuenta como un movimiento más.
void PantallaManual::deshacer() {
    if (estado != Estado::Jugando || historial.vacia()) return;
    const int celdaPieza = historial.desapilar();      // Celda donde quedó la pieza tras el movimiento
    const int hueco = tablero.indiceHueco();
    const int pieza = tablero.obtener(celdaPieza);
    tablero.mover(celdaPieza);
    vista.animar(pieza, celdaPieza, hueco);
    ++movimientos;
    celdaSugerida = -1;
}

// Cierra la partida: si ganó, calcula los puntos y los acumula en el archivo del jugador.
void PantallaManual::terminarPartida(bool gano) {
    if (gano) {
        estado = Estado::Ganado;
        const int puntos = nivel->calcularPuntos(movimientos, static_cast<int>(tiempo), sugerenciasUsadas);
        const int total = app.puntuaciones().sumarPuntos(app.alias, puntos);
        mensaje = "RESUELTO +" + std::to_string(puntos) + " PUNTOS\nTOTAL: " + std::to_string(total);
        colorMensaje = Tema::Exito;
    } else {
        estado = Estado::Perdido;
        mensaje = "SE ACABÓ EL TIEMPO\nSIN PUNTOS";
        colorMensaje = Tema::Error;
    }
}

// Clic sobre un botón o sobre una pieza del tablero.
void PantallaManual::alHacerClic(Vector2 punto) {
    if (botonNuevo.contiene(punto)) nuevoJuego();
    else if (botonSugerir.contiene(punto)) sugerirMovimiento();
    else if (botonDeshacer.contiene(punto)) deshacer();
    else if (botonRegresar.contiene(punto)) app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaMenu(app)));
    else intentarMover(vista.celdaEn(punto));
}

// Atajos de teclado: N nuevo juego, H sugerir, U deshacer, Escape regresar.
void PantallaManual::alPulsarTecla(int tecla) {
    switch (tecla) {
        case KEY_N: nuevoJuego(); break;
        case KEY_H: sugerirMovimiento(); break;
        case KEY_U: deshacer(); break;
        case KEY_ESCAPE: app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaMenu(app))); break;
        default: break;
    }
}

// Avanza la animación y el cronómetro; si se agota el tiempo del nivel, termina la partida.
void PantallaManual::actualizar(float dt) {
    vista.actualizar(dt);
    if (estado == Estado::Jugando) {
        tiempo += dt;
        const int limite = nivel->tiempoLimite();
        if (limite > 0 && tiempo >= limite) terminarPartida(false);
    }
}

// Dibuja el título, el tablero, los contadores, los botones y el mensaje.
void PantallaManual::dibujar() {
    const Font& fuente = app.fuente();
    const Vector2 cursor = GetMousePosition();

    Dibujo::textoCentrado(fuente, app.alias + " - " + nivel->nombre(), 22, Tema::Texto, 365, 62);
    vista.dibujar(tablero, celdaSugerida);

    // Contadores bajo el tablero.
    Dibujo::textoCentrado(fuente, "MOVIMIENTOS " + std::to_string(movimientos), 20, Tema::Texto, 365, 512);
    const int permitidas = nivel->sugerenciasPermitidas();
    const int limite = nivel->tiempoLimite();
    std::string detalle = "TIEMPO " + Formato::tiempo(static_cast<int>(tiempo));
    if (limite > 0) detalle += " DE " + Formato::tiempo(limite);
    detalle += "    SUGERENCIAS " + std::to_string(sugerenciasUsadas);
    if (permitidas >= 0) detalle += " DE " + std::to_string(permitidas);
    Dibujo::textoCentrado(fuente, detalle, 14, Tema::TextoTenue, 365, 545);

    // Los botones de sugerir y deshacer solo funcionan mientras se juega.
    botonSugerir.setHabilitado(estado == Estado::Jugando);
    botonDeshacer.setHabilitado(estado == Estado::Jugando && !historial.vacia());
    botonNuevo.dibujar(cursor);
    botonSugerir.dibujar(cursor);
    botonDeshacer.dibujar(cursor);
    botonRegresar.dibujar(cursor);

    Dibujo::texto(fuente, mensaje, 16, colorMensaje, 640, 425, 1.5f);
}

// ============================================================================
//                            PantallaInteligente
// ============================================================================

// Crea los tableros, los botones y un inicio aleatorio; la meta empieza en la clásica.
PantallaInteligente::PantallaInteligente(Aplicacion& aplicacion)
    : Pantalla(aplicacion),
      modo(Modo::Edicion),
      heuristica(&manhattan),
      vistaInicio(aplicacion.fuente(), 70, 130, 300),
      vistaMeta(aplicacion.fuente(), 590, 130, 300),
      botonAleatorio(aplicacion.fuente(), "ALEATORIO", 35, 560, 190, 44),
      botonHeuristica(aplicacion.fuente(), "", 245, 560, 260, 44, 15),
      botonResolver(aplicacion.fuente(), "RESOLVER", 525, 560, 190, 44),
      botonRegresar(aplicacion.fuente(), "REGRESAR", 735, 560, 190, 44),
      botonEditar(aplicacion.fuente(), "EDITAR", 120, 560, 200, 44),
      botonRepetir(aplicacion.fuente(), "REPETIR", 380, 560, 200, 44),
      botonRegresarSolucion(aplicacion.fuente(), "REGRESAR", 640, 560, 200, 44),
      tableroSeleccionado(-1), celdaSeleccionada(-1),
      paso(0), reproduciendo(false), acumulado(0.f), colorMensaje(Tema::Texto) {
    inicio = Tablero::generarAleatorio(meta, app.generador());
    botonHeuristica.setEtiqueta("HEURÍSTICA: MANHATTAN");
}

// Valida que exista solución y, de haberla, calcula la ruta completa con A* y empieza a reproducirla.
void PantallaInteligente::resolver() {
    // Un tablero solo es alcanzable si la paridad de inversiones de inicio y meta coincide.
    if (!inicio.esResoluble(meta)) {
        mensaje = "SIN SOLUCIÓN: LA PARIDAD DE INICIO Y META ES DISTINTA";
        colorMensaje = Tema::Error;
        return;
    }
    if (inicio == meta) {
        mensaje = "EL INICIO YA ES IGUAL A LA META";
        colorMensaje = Tema::Error;
        return;
    }

    AEstrella buscador(*heuristica);
    resultado = buscador.buscar(inicio, meta, -1, 400000);   // Sin límite de altura
    if (!resultado.solucionCompleta) {
        mensaje = "NO SE HALLÓ SOLUCIÓN DENTRO DEL LÍMITE DE NODOS";
        colorMensaje = Tema::Error;
        return;
    }

    modo = Modo::Reproduccion;
    vistaInicio.detener();
    paso = 0;
    reproduciendo = true;
    acumulado = 0.f;
    tableroSeleccionado = celdaSeleccionada = -1;
    mensaje.clear();
}

// Muestra el siguiente estado de la traza de la solución.
void PantallaInteligente::avanzar() {
    if (paso >= static_cast<int>(resultado.pasos.size())) return;
    const PasoSolucion& siguiente = resultado.pasos[paso];
    vistaInicio.animar(siguiente.pieza, siguiente.celda, resultado.traza[paso].indiceHueco());
    ++paso;
    if (paso == static_cast<int>(resultado.pasos.size())) {
        reproduciendo = false;
        mensaje = "META ALCANZADA EN " + std::to_string(paso) + " PASOS";
        colorMensaje = Tema::Exito;
    }
}

// Regresa al estado anterior de la traza.
void PantallaInteligente::retroceder() {
    if (paso <= 0) return;
    --paso;
    const PasoSolucion& anterior = resultado.pasos[paso];
    vistaInicio.animar(anterior.pieza, resultado.traza[paso].indiceHueco(), anterior.celda);
    mensaje.clear();
}

// Primer clic: selecciona una casilla. Segundo clic en el mismo tablero: intercambia ambas casillas.
// Como siempre se intercambian dos casillas, el tablero conserva una permutación válida.
void PantallaInteligente::seleccionarOIntercambiar(int tablero, int celda) {
    if (tableroSeleccionado == tablero && celdaSeleccionada >= 0) {
        if (celda != celdaSeleccionada) {
            Tablero& objetivo = (tablero == 0) ? inicio : meta;
            objetivo.intercambiar(celdaSeleccionada, celda);
        }
        tableroSeleccionado = celdaSeleccionada = -1;  // Se deselecciona (también al tocar la misma casilla)
    } else {
        tableroSeleccionado = tablero;
        celdaSeleccionada = celda;
    }
    mensaje.clear();
}

// Clics en edición (casillas y botones) o en reproducción (botones).
void PantallaInteligente::alHacerClic(Vector2 punto) {
    if (modo == Modo::Edicion) {
        if (botonAleatorio.contiene(punto)) {
            inicio = Tablero::generarAleatorio(meta, app.generador());
            mensaje.clear();
        } else if (botonHeuristica.contiene(punto)) {
            // Alterna entre las dos heurísticas (ambas se usan a través de la clase base).
            heuristica = (heuristica == &manhattan) ? static_cast<const Heuristica*>(&malColocadas)
                                                    : static_cast<const Heuristica*>(&manhattan);
            botonHeuristica.setEtiqueta("HEURÍSTICA: " + std::string(heuristica == &manhattan ? "MANHATTAN" : "HAMMING"));
        } else if (botonResolver.contiene(punto)) {
            resolver();
        } else if (botonRegresar.contiene(punto)) {
            app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaMenu(app)));
        } else {
            // Clic sobre una casilla de alguno de los dos tableros (o fuera, que deselecciona).
            int celda = vistaInicio.celdaEn(punto);
            if (celda >= 0) seleccionarOIntercambiar(0, celda);
            else if ((celda = vistaMeta.celdaEn(punto)) >= 0) seleccionarOIntercambiar(1, celda);
            else tableroSeleccionado = celdaSeleccionada = -1;
        }
    } else {
        if (botonEditar.contiene(punto)) {
            modo = Modo::Edicion;
            reproduciendo = false;
            mensaje.clear();
        } else if (botonRepetir.contiene(punto)) {
            vistaInicio.detener();
            paso = 0;                                  // Vuelve al inicio y reproduce de nuevo
            reproduciendo = true;
            acumulado = 0.f;
            mensaje.clear();
        } else if (botonRegresarSolucion.contiene(punto)) {
            app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaMenu(app)));
        }
    }
}

// Escape regresa al menú; en reproducción: espacio pausa, flechas avanzan o retroceden un paso.
void PantallaInteligente::alPulsarTecla(int tecla) {
    if (tecla == KEY_ESCAPE) {
        app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaMenu(app)));
        return;
    }
    if (modo != Modo::Reproduccion) return;
    if (tecla == KEY_RIGHT) { reproduciendo = false; avanzar(); }
    else if (tecla == KEY_LEFT) { reproduciendo = false; retroceder(); }
    else if (tecla == KEY_SPACE) { reproduciendo = !reproduciendo; acumulado = 0.f; }
}

// Avanza la animación y, si la reproducción automática está activa, muestra un paso cada 0.7 s.
void PantallaInteligente::actualizar(float dt) {
    vistaInicio.actualizar(dt);
    if (modo == Modo::Reproduccion && reproduciendo) {
        acumulado += dt;
        if (acumulado >= 0.7f) {
            acumulado = 0.f;
            avanzar();
        }
    }
}

// Dibuja la pantalla según el modo actual.
void PantallaInteligente::dibujar() {
    if (modo == Modo::Edicion) dibujarEdicion();
    else dibujarReproduccion();
}

// Pantalla de edición: dos tableros editables, instrucción, validación de solución y botones.
void PantallaInteligente::dibujarEdicion() {
    const Font& fuente = app.fuente();
    const Vector2 cursor = GetMousePosition();

    Dibujo::textoCentrado(fuente, "INICIO", 20, Tema::Texto, 220, 92);
    Dibujo::textoCentrado(fuente, "META", 20, Tema::Texto, 740, 92);
    vistaInicio.dibujar(inicio, -1, tableroSeleccionado == 0 ? celdaSeleccionada : -1);
    vistaMeta.dibujar(meta, -1, tableroSeleccionado == 1 ? celdaSeleccionada : -1);

    Dibujo::textoCentrado(fuente, "INTERCAMBIA CASILLAS CON CLIC", 18, Tema::Texto, 480, 455);

    // Aviso en vivo de si el inicio puede llegar a la meta.
    const bool resoluble = inicio.esResoluble(meta);
    Dibujo::textoCentrado(fuente, resoluble ? "TIENE SOLUCIÓN" : "SIN SOLUCIÓN", 16,
                          resoluble ? Tema::TextoTenue : Tema::Error, 480, 490);
    Dibujo::textoCentrado(fuente, mensaje, 16, Tema::Error, 480, 520);

    botonAleatorio.dibujar(cursor);
    botonHeuristica.dibujar(cursor);
    botonResolver.dibujar(cursor);
    botonRegresar.dibujar(cursor);
}

// Pantalla de reproducción: paso actual, siguiente movimiento, estadísticas de A* y botones.
void PantallaInteligente::dibujarReproduccion() {
    const Font& fuente = app.fuente();
    const Vector2 cursor = GetMousePosition();
    const int total = static_cast<int>(resultado.pasos.size());

    Dibujo::textoCentrado(fuente, "PASO " + std::to_string(paso) + " DE " + std::to_string(total), 20, Tema::Texto, 220, 92);
    Dibujo::textoCentrado(fuente, "META", 20, Tema::Texto, 740, 92);
    // La siguiente pieza a mover se marca en azul claro.
    vistaInicio.dibujar(resultado.traza[paso], paso < total ? resultado.pasos[paso].celda : -1);
    vistaMeta.dibujar(meta);

    if (paso < total) {
        const int hueco = resultado.traza[paso].indiceHueco();
        Dibujo::textoCentrado(fuente, "SIGUIENTE: PIEZA " + std::to_string(resultado.pasos[paso].pieza) + " " +
                              Formato::direccion(resultado.pasos[paso].celda, hueco), 18, Tema::Texto, 480, 455);
    }
    Dibujo::textoCentrado(fuente, mensaje, 18, colorMensaje, 480, 485);

    // Estadísticas de la búsqueda A*.
    std::ostringstream datos;
    datos << "HEURÍSTICA " << (heuristica == &manhattan ? "MANHATTAN" : "HAMMING")
          << "    NODOS EXPANDIDOS " << resultado.nodosExpandidos
          << "    NODOS GENERADOS " << resultado.nodosGenerados
          << "    " << static_cast<int>(resultado.milisegundos + 0.5) << " MS";
    Dibujo::textoCentrado(fuente, datos.str(), 13, Tema::TextoTenue, 480, 520);
    Dibujo::textoCentrado(fuente, "ESPACIO: PAUSA    FLECHAS: PASO A PASO", 13, Tema::TextoTenue, 480, 538);

    botonEditar.dibujar(cursor);
    botonRepetir.dibujar(cursor);
    botonRegresarSolucion.dibujar(cursor);
}

// ============================================================================
//                             PantallaPuntuaciones
// ============================================================================

// Carga el archivo de puntuaciones y lo deja ordenado de mayor a menor.
PantallaPuntuaciones::PantallaPuntuaciones(Aplicacion& aplicacion)
    : Pantalla(aplicacion),
      botonAnterior(aplicacion.fuente(), "ANTERIOR", 120, 560, 200, 44),
      botonSiguiente(aplicacion.fuente(), "SIGUIENTE", 380, 560, 200, 44),
      botonRegresar(aplicacion.fuente(), "REGRESAR", 640, 560, 200, 44),
      pagina(0) {
    app.puntuaciones().cargar();
    reporte = app.puntuaciones().reporteOrdenado();
}

// Calcula cuántas páginas hacen falta (siempre al menos una).
int PantallaPuntuaciones::totalPaginas() const {
    const int total = static_cast<int>(reporte.size());
    return std::max(1, (total + FILAS_POR_PAGINA - 1) / FILAS_POR_PAGINA);
}

// Cambia de página o regresa al menú.
void PantallaPuntuaciones::alHacerClic(Vector2 punto) {
    if (botonAnterior.contiene(punto)) --pagina;
    else if (botonSiguiente.contiene(punto)) ++pagina;
    else if (botonRegresar.contiene(punto)) app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaMenu(app)));
}

// Escape regresa al menú.
void PantallaPuntuaciones::alPulsarTecla(int tecla) {
    if (tecla == KEY_ESCAPE) app.cambiarPantalla(std::unique_ptr<Pantalla>(new PantallaMenu(app)));
}

// Mantiene la página dentro del rango válido.
void PantallaPuntuaciones::actualizar(float) {
    pagina = std::max(0, std::min(pagina, totalPaginas() - 1));
}

// Dibuja el título con la página, los encabezados, las filas de la página actual y los botones.
void PantallaPuntuaciones::dibujar() {
    const Font& fuente = app.fuente();
    const Vector2 cursor = GetMousePosition();

    Dibujo::textoCentrado(fuente, "PUNTUACIONES " + std::to_string(pagina + 1) + " DE " + std::to_string(totalPaginas()),
                          20, Tema::Texto, 480, 40);

    // Encabezados y línea separadora.
    Dibujo::texto(fuente, "JUGADOR", 16, Tema::Texto, 230, 100);
    Dibujo::texto(fuente, "PUNTOS", 16, Tema::Texto, 520, 100);
    Dibujo::texto(fuente, "FECHA", 16, Tema::Texto, 700, 100);
    DrawLineEx(Vector2{110, 130}, Vector2{850, 130}, 1.f, Tema::Linea);

    if (reporte.empty())
        Dibujo::textoCentrado(fuente, "AÚN NO HAY PUNTUACIONES", 18, Tema::TextoTenue, 480, 300);

    // Filas de la página actual.
    const int primero = pagina * FILAS_POR_PAGINA;
    const int ultimo = std::min(static_cast<int>(reporte.size()), primero + FILAS_POR_PAGINA);
    for (int i = primero; i < ultimo; ++i) {
        const float y = 145 + (i - primero) * 38;
        Dibujo::texto(fuente, std::to_string(i + 1), 16, Tema::Texto, 120, y);
        Dibujo::texto(fuente, reporte[i].alias, 16, Tema::Texto, 230, y);
        Dibujo::texto(fuente, std::to_string(reporte[i].puntos), 16, Tema::Texto, 520, y);
        Dibujo::texto(fuente, reporte[i].fecha, 16, Tema::Texto, 700, y);
    }

    botonAnterior.setHabilitado(pagina > 0);
    botonSiguiente.setHabilitado(pagina < totalPaginas() - 1);
    botonAnterior.dibujar(cursor);
    botonSiguiente.dibujar(cursor);
    botonRegresar.dibujar(cursor);
}
