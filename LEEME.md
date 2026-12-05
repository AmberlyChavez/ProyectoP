# Puzzle-8 con A*

Juego del 8-puzzle en C++ con la librería gráfica raylib.

**Integrantes:** [Nombre del integrante 1] / [Nombre del integrante 2]

## Requisitos del sistema
- Windows, Linux o macOS con soporte de OpenGL 3.3.
- Compilador de C++17 (MinGW-w64, GCC, Clang o Visual Studio 2019+).
- [raylib 5.x](https://www.raylib.com/). Con CMake no hace falta instalarla: se descarga sola (requiere internet la primera vez).

## Compilar y ejecutar

### Con CMake (recomendado)
```
cmake -S . -B build
cmake --build build
./build/puzzle8        (en Windows: build\puzzle8.exe)
```

### Con g++ directo (Windows con MinGW y raylib instalada)
```
g++ -std=c++17 src/*.cpp -o puzzle8.exe -I<ruta-raylib>/include -L<ruta-raylib>/lib -lraylib -lopengl32 -lgdi32 -lwinmm
```
En PowerShell, sustituye `src/*.cpp` por la lista de archivos de `src/` separados por espacios.

Ejecuta el juego desde la carpeta donde quieras que se cree `puntuaciones.txt`.

## Cómo se juega
- **Modo manual:** escribe tu alias, elige nivel (FÁCIL o DIFÍCIL) y haz clic en las piezas junto al hueco. Botones: NUEVO JUEGO, SUGERIR (A*), DESHACER. Atajos: N, H, U, Esc.
- **Modo inteligente:** haz clic en dos casillas para intercambiarlas (inicio y meta), pulsa RESOLVER y se reproduce la solución de A* paso a paso. Espacio pausa; flechas avanzan o retroceden.
- **Puntuaciones:** reporte de mayor a menor, acumulado por alias.

## Estructura
- `src/` código fuente del juego.
- `tests/prueba_nucleo.cpp` pruebas de consola de la lógica (`cmake --build build --target prueba_nucleo`).
