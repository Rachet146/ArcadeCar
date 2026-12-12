# ArcadeCar

Funciona como los clásicos tipo OutRun o Pole Position, siguiendo el tutorial de Javidx9.


## Características
Carretera con perspectiva y franjas de hierba y bordillos que avanzan según la velocidad.
Pista definida por tramos, cada uno con su curvatura y su longitud.
Contador de vueltas y distancia recorrida
La línea de salida se marca con un color distinto en el primer tramo

## Controles
W	Acelerar
A	Girar a la izquierda
D	Girar a la derecha

Si sueltas W, el coche frena solo.

## Cómo funciona
Perspectiva. Para cada fila de la mitad inferior de la pantalla se calcula Perspective, de 0 (horizonte) a 1 (parte inferior). El ancho de la carretera crece de forma lineal con ese valor.
Curvas. El centro de la carretera se desplaza con Curvature * (1 - Perspective)³: lo lejano se mueve mucho y lo cercano casi nada, lo que da la sensación de curva.
Pista. vecTrack es una lista de tramos. Cada uno guarda (curvatura, longitud). El coche mira en qué tramo está según la distancia recorrida y mueve poco a poco la curvatura actual hacia la del tramo.
Franjas. El color de la hierba y de los bordillos se decide con un sin() que depende de la perspectiva y de la distancia recorrida, así parecen venir hacia ti.
Coche. Su posición horizontal depende de la diferencia entre la curvatura del jugador y la de la carretera.


## Compilar

Requisitos:

Compilador de C++
CMake
SDL3 y SDL3_ttf
bash
mkdir build
cd build
cmake ..
cmake --build .
Fuente

El HUD carga la fuente desde una ruta de Windows:

cpp
TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 24);

Si no estás en Windows, o no tienes Arial, cambia esa línea por la ruta de cualquier archivo .ttf.
