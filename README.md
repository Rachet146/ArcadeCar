Un juego de carreras arcade con pseudo-3D, escrito en C++ con SDL3 como proyecto de aprendizaje.

Funciona como los clásicos tipo OutRun o Pole Position: no hay un mundo 3D real.
La carretera se dibuja fila a fila de pantalla, y la perspectiva sale de estrechar la carretera hacia el horizonte 
y de desplazar el centro según la curvatura de cada tramo.


Características
Carretera con perspectiva y franjas de hierba y bordillos que avanzan según la velocidad
Pista definida por tramos, cada uno con su curvatura y su longitud
Curvas suaves: la curvatura actual se acerca poco a poco a la del tramo
Aceleración, frenado progresivo y penalización al salirse de la carretera
Contador de vueltas y distancia recorrida
La línea de salida se marca con un color distinto en el primer tramo
Controles
Tecla	Acción
W	Acelerar
A	Girar a la izquierda
D	Girar a la derecha

Si sueltas W, el coche frena solo.

Cómo funciona
Perspectiva. Para cada fila de la mitad inferior de la pantalla se calcula Perspective, de 0 (horizonte) a 1 (parte inferior). El ancho de la carretera crece de forma lineal con ese valor.
Curvas. El centro de la carretera se desplaza con Curvature * (1 - Perspective)³: lo lejano se mueve mucho y lo cercano casi nada, lo que da la sensación de curva.
Pista. vecTrack es una lista de tramos. Cada uno guarda (curvatura, longitud). El coche mira en qué tramo está según la distancia recorrida y mueve poco a poco la curvatura actual hacia la del tramo.
Franjas. El color de la hierba y de los bordillos se decide con un sin() que depende de la perspectiva y de la distancia recorrida, así parecen venir hacia ti.
Coche. Su posición horizontal depende de la diferencia entre la curvatura del jugador y la de la carretera.


Compilar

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

Estructura del proyecto
Racing.cpp          Programa principal: coche, carretera y bucle del juego
classes/            Pequeño motor sobre SDL3
CMakeLists.txt      Configuración de compilación
Créditos
Las clases de la carpeta classes/ (Window, Timer, Input, Rectangle, Line, Label, Vector2...) pertenecen a mi repositorio myfirstengine.
La técnica del juego sigue el tutorial Code-It-Yourself! Retro Arcade Racing Game de javidx9 (OneLoneCoder), con algunos cambios míos.
Por hacer
[ ] Dibujar un rectángulo por zona en lugar de uno por píxel
[ ] Cielo y montañas en la mitad superior
[ ] Cargar la fuente desde una carpeta assets/ del proyecto
