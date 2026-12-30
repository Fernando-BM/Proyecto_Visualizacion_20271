# Proyecto_Visualizacion_20271

Repositorio de proyectos para la materia de Visualización.

## Integrantes

- Mancera Quiroz Javier Alejandro
- Bernal Martínez Fernando

## Descripción

Visualizador interactivo 3D desarrollado en **OpenGL 4.1 (Core)** y **C++17** con interfaz gráfica en **Dear ImGui**. Permite explorar superficies matemáticas tridimensionales junto con su **campo escalar** (con isolíneas/contornos configurables) y su **campo vectorial** (con *glyphs* de líneas o flechas y distintos mapas de color).

Al iniciar la aplicación se muestra un menú modal para elegir la función inicial.


## Compilar y ejecutar

Compilar:

```bash
cmake -B build
cmake --build build
```

Ejecutar (desde la raíz del proyecto, para que encuentre las carpetas `shaders/` y `obj/`):

```bash
./build/visualizador
```

---

### Funciones disponibles

| Tecla | Nombre | Fórmula |
| :---: | :--- | :--- |
| `1` | Onda radial | $f(x, z) = \sin(\sqrt{x^2 + z^2})$ |
| `2` | Olas de mar | $f(x, z) = \sin(x) \cdot \cos(z)$ |
| `3` | Himmelblau | $f(x, z) = (x^2 + z - 11)^2 + (x + z^2 - 7)^2$ |
| `4` | Silla Gaussiana | $f(x, z) = (x^2 - z^2) \cdot e^{-(x^2 + z^2)}$ |
| `5` | Onda Senoidal | $f(x, z) = \sin(x + z)$ |

### Características principales

- **Malla 3D configurable:** ajuste de resolución (ancho y largo), escala en $Y$ y tamaño del dominio, con modos de renderizado en triángulos, líneas o puntos.
- **Campo escalar:** visualización sobre el plano con activación/desactivación de curvas de contorno y slider de número de isolíneas (2 a 30).
- **Campo vectorial:** representación mediante *Glyph Líneas* o *Glyph Flechas*, control de densidad (flechas por eje) y tamaño de flechas.
- **Mapas de color con leyenda:** *Viridis*, *Plasma*, *Arcoíris*, *Frío - Cálido* y *Escala de grises*.
- **Ejes coordenados y rotación:** referencia visual de ejes en el origen y rotación sobre los ejes X, Y o Z desde la interfaz o teclado.

---

## Controles y atajos de teclado

### Malla y cámara

| Tecla / Acción | Función |
| :--- | :--- |
| `Clic izquierdo + arrastrar` | Rotar cámara orbital |
| `Enter` | Reiniciar posición de la cámara |
| `Esc` | Cerrar la aplicación |
| `+` / `=` | Aumentar resolución de la malla (+50 en ancho y largo) |
| `-` | Disminuir resolución de la malla (-50 en ancho y largo) |
| `↑` (Flecha arriba) | Aumentar el dominio de la malla (+2.0) |
| `↓` (Flecha abajo) | Disminuir el dominio de la malla (-2.0) |

### Modelos, primitivas y rotación

| Tecla | Función |
| :--- | :--- |
| `1` – `5` | Cambiar entre las funciones matemáticas |
| `T` | Modo de dibujo: **Triángulos** |
| `L` | Modo de dibujo: **Líneas** |
| `P` | Modo de dibujo: **Puntos** |
| `X` (mantener) | Rotar el modelo sobre el eje X |
| `Y` (mantener) | Rotar el modelo sobre el eje Y |
| `Z` (mantener) | Rotar el modelo sobre el eje Z |

---

## Capturas de pantalla

| Selector inicial | Onda radial |
| :---: | :---: |
| ![Selector inicial](images/1.jpg) | ![Onda radial](images/2.jpg) |

| Olas de mar | Himmelblau |
| :---: | :---: |
| ![Olas de mar](images/3.png) | ![Himmelblau](images/4.png) |

| Silla Gaussiana | Onda Senoidal |
| :---: | :---: |
| ![Silla Gaussiana](images/5.png) | ![Onda Senoidal](images/6.png) |

---

## Dependencias

- Compilador con soporte de C++17
- CMake
- GLFW, GLEW y GLM
- Dear ImGui (incluida en `libs/`)

### Instalación en Ubuntu/Debian

```bash
sudo apt install build-essential cmake libglfw3-dev libglew-dev libglm-dev
