#include "Puntuaciones.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>

// Guarda el nombre del archivo de texto donde se almacenan las puntuaciones.
GestorPuntuaciones::GestorPuntuaciones(const std::string& nombreArchivo) : archivo(nombreArchivo) {}

// Lee cada línea "alias;puntos;fecha". Las líneas mal formadas se ignoran.
void GestorPuntuaciones::cargar() {
    registros.clear();
    std::ifstream entrada(archivo);
    std::string linea;
    while (std::getline(entrada, linea)) {
        std::size_t p1 = linea.find(';');
        std::size_t p2 = (p1 == std::string::npos) ? std::string::npos : linea.find(';', p1 + 1);
        if (p1 == std::string::npos || p2 == std::string::npos) continue;
        try {
            RegistroJugador r;
            r.alias = linea.substr(0, p1);
            r.puntos = std::stoi(linea.substr(p1 + 1, p2 - p1 - 1));
            r.fecha = linea.substr(p2 + 1);
            registros.push_back(r);
        } catch (...) {
            // Línea con puntos no numéricos: se omite sin detener el programa.
        }
    }
}

// Sobrescribe el archivo con el contenido actual.
void GestorPuntuaciones::guardar() const {
    std::ofstream salida(archivo);
    for (const RegistroJugador& r : registros)
        salida << r.alias << ';' << r.puntos << ';' << r.fecha << '\n';
}

// Si el alias ya existe (sin distinguir mayúsculas) se acumulan los puntos; si no, se crea el registro.
int GestorPuntuaciones::sumarPuntos(const std::string& alias, int puntos) {
    const std::string limpio = limpiarAlias(alias);
    for (RegistroJugador& r : registros) {
        if (aMinusculas(r.alias) == aMinusculas(limpio)) {
            r.puntos += puntos;
            r.fecha = fechaActual();
            guardar();
            return r.puntos;
        }
    }
    registros.push_back(RegistroJugador{limpio, puntos, fechaActual()});
    guardar();
    return puntos;
}

// Devuelve una copia ordenada de mayor a menor puntuación (empates por alias).
std::vector<RegistroJugador> GestorPuntuaciones::reporteOrdenado() const {
    std::vector<RegistroJugador> copia = registros;
    std::sort(copia.begin(), copia.end(), [](const RegistroJugador& a, const RegistroJugador& b) {
        if (a.puntos != b.puntos) return a.puntos > b.puntos;
        return aMinusculas(a.alias) < aMinusculas(b.alias);
    });
    return copia;
}

// Normaliza el alias: quita ';' y caracteres de control, recorta espacios, limita a 12 caracteres,
// lo pasa a mayúsculas y usa "JUGADOR" si queda vacío.
std::string GestorPuntuaciones::limpiarAlias(const std::string& alias) {
    std::string limpio;
    for (char c : alias)
        if (c != ';' && static_cast<unsigned char>(c) >= 32) limpio += c;
    // Recorta espacios al inicio y al final.
    std::size_t inicio = limpio.find_first_not_of(' ');
    std::size_t fin = limpio.find_last_not_of(' ');
    limpio = (inicio == std::string::npos) ? "" : limpio.substr(inicio, fin - inicio + 1);
    if (limpio.size() > 12) limpio.resize(12);
    // El alias se guarda siempre en mayúsculas para que se vea uniforme en el reporte.
    for (char& c : limpio) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if (limpio.empty()) limpio = "Jugador";
    return limpio;
}

// Devuelve la fecha actual del sistema con formato dd/mm/aaaa.
std::string GestorPuntuaciones::fechaActual() {
    std::time_t ahora = std::time(nullptr);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%d/%m/%Y", std::localtime(&ahora));
    return buffer;
}

// Devuelve una copia del texto en minúsculas (sirve para comparar alias sin distinguir mayúsculas).
std::string GestorPuntuaciones::aMinusculas(const std::string& texto) {
    std::string r = texto;
    for (char& c : r) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return r;
}
