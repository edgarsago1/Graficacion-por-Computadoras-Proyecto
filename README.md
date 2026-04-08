## Proyecto: Proyecto GC de Medio Semestre
Carga de archivos OBJ, su interpretación y manejo en OpenGL para su dibujado en ventana.

Se siguió la estructura del repositorio [openGL3D](https://github.com/Htska/Graficacion-por-Computadoras/tree/main/openGL3D), así como la reutilización de sus diversas funciones para el despliegue, modificando y añadiendo archivos para emplear soluciones propias

Este programa es también una extensión del repositorio [Práctica 3](https://github.com/edgarsago1/Graficacion-por-Computadoras-Practica3), en el cuál se implementaron las estructuras de vectores y matrices en 3c y 4 dimensiones para su uso en el dibujado de figuras mediante OpenGL.

###  Requerimientos.
Se recomienda obtener las versiones más recientes de las siguientes paqueterías: OpenGL, glfw y GLEW.
Así como versión mínima 3.24 del compilador de cmake.
De forma inicial, Cmake espera que la compilación y ejecución  se haga desde un sistema Linux o Mac, pero este programa es compatible con Windows al hacer las siguientes adaptaciones al file CMakeLists.txt:
```
cmake_minimum_required(VERSION 3.24)
project(3d)

# Estándar de C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Flags del compilador
if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
elseif (MSVC)
    add_compile_options(/W4)
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Encontrar librerías
find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(GLEW REQUIRED)

# Archivos fuente
file(GLOB_RECURSE SOURCES ${PROJECT_SOURCE_DIR}/src/*.cpp)

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} 
    OpenGL::GL
    glfw
    GLEW::GLEW
)
if (WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:${PROJECT_NAME}>
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND_EXPAND_LISTS
    )
endif()
```
Considere las especificaciones de su propio sistema.

### Ejecución:
En el directorio raíz del proyecto (Linux/Mac)
```
cmake -B build
cmake --build build
```
Para correr el programa:
```
./build/3d
```
En el caso de usar Windows, en el directorio raiz del proyecto
```
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE="C:/Su dirección de Cmake/"
cmake --build build
```
Para correr el programa:
```
.\build\Debug\3d.exe   
```
### Features
Se imprime en terminal los registros de cada OBJ: Número de vértices, número de caras, y el Bounding Box del modelo (mínimo y máximo en cada eje)
Se hace una escala para que los modelos puedan verse correctamente.

Se colocan los archivos obj en la carpeta  `/obj/  `, por defecto tenemos 4 arhcivos para hacer las pruebas de carga, pero pueden colocarse los archivos que sean (Importante considerar que puede tomar más tiempo el programa en inciar mientras más archivos tengamos o mayor sea su tamaño)

Después de que los OBJs sean cargados, empézará el despliegue de las figuras. A continuación un ejemplo de cada una de las features del programa.

Mediante la tecla Flecha Derecha, puede cambiar el modelo que se está visualizando
![change](./media/change_models.gif)

Mediante las teclas 1, 2 y 3 puede cambiarse la manera en la que se dibujan los objetos, siendo nubes de vértices, líneas o caras.
![draw](./media/change_draw.gif)

Mediante las teclas A y D puede rotarse el modelo de izquierda a derecha respectivamente.
![left/right](./media/rotate_lr.gif)

Mediante las teclas W y S puede rotarse el modelo de arriba a abajo respectivamente.
![up/down](./media/rotate_ud.gif)

Mediante la tecla R puede restablecerse la posición del modelo
![reset](./media/reset.gif)