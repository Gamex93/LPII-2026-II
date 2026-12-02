# GABO ARCADE — Modelo A

**Proyecto:** II Proyecto: Minijuego (Modelo A: Laberinto arcade: un jugador, duelo y serpiente)  
**Asignatura:** Lenguaje de Programación II (C++) — Sección A — Lapso 2026-II  
**Institución:** Instituto Universitario Politécnico «Santiago Mariño»  
**Integrantes:** Jean Franco (C.I. 33.863.924) y Alexson Martinez (C.I. 33.864.148)

---

## 1. Descripción del proyecto

**GABO ARCADE** es un minijuego arcade desarrollado en C++ estructurado para consola de Windows, diseñado con centrado dinámico adaptable a la ventana, animación de iluminación en el título principal, navegación por flechas o teclas numéricas y marcadores visuales de gran tamaño sin parpadeo (`gotoxy`, `kbhit()`, `getch()` y `SetConsoleTextAttribute`). Todo el código respeta estrictamente las restricciones del modelo sin usar matrices, `string`, `vector`, `struct`, clases, `enum`, archivos ni variables globales no constantes.

* **Modo 1 — Un jugador (Laberinto de 10 niveles):** El jugador controla el personaje `A` a través de 10 niveles progresivos con patrullas móviles `X` que rebotan contra paredes, puertas temporales `=` que abren y cierran, power-ups estratégicos (`S` escudo de 6 s, `C` congelar enemigos 5 s y `+` vida extra) y un límite de 60 segundos en el nivel 10. Se gana alcanzando la meta `M` en el nivel 10 y se pierde si se acaban las 3 vidas (corazones grandes) o se agota el tiempo en el último nivel.
* **Modo 2 — Dos jugadores (Duelo con mapas aleatorios):** Dos jugadores compiten en el mismo teclado eligiendo entre dos estilos de mapa («Coliseo» o «Bifurcación») con bloques internos aleatorios y simétricos generados en cada partida. Gana quien llegue primero a la meta `M` o quien sobreviva si el rival choca contra una pared; además, tomar el boost `+` vuelve rojo al jugador durante 10 segundos y le permite eliminar al oponente al tocarlo.
* **Modo 3 — The Snake (3 niveles):** El jugador guía a la serpiente (`@` cabeza y `o` cuerpo almacenado en arreglos unidimensionales) para comer 10 frutas `*` por nivel y avanzar hasta completar los 3 niveles, aumentando la velocidad y la cantidad de obstáculos fijos en cada etapa. Se gana superando el nivel 3 y se pierde al chocar contra el borde, un obstáculo o el propio cuerpo.

---

## 2. Controles de cada jugador

* **Menús y pantallas finales:**
  * Flechas Arriba/Abajo o Izquierda/Derecha (y `W` / `S`) para moverse, `Enter` para confirmar o teclas numéricas `1`–`5` (`1`–`2` en selección de mapa).
  * `Enter` exclusivo en pantallas finales/salida para volver al menú o cerrar sin saltos accidentales.
* **Modo 1 — Un jugador (Laberinto):**
  * Moverse: `W`, `A`, `S`, `D` o Flechas (`Arriba`, `Abajo`, `Izquierda`, `Derecha`).
  * Volver al menú en partida: `ESC`.
* **Modo 2 — Dos jugadores (Duelo):**
  * Jugador 1 (`1`, verde): `W`, `A`, `S`, `D`.
  * Jugador 2 (`2`, celeste): Flechas (`Arriba`, `Abajo`, `Izquierda`, `Derecha`).
  * Volver al menú en partida: `ESC`.
* **Modo 3 — The Snake:**
  * Moverse: `W`, `A`, `S`, `D` o Flechas (`Arriba`, `Abajo`, `Izquierda`, `Derecha`).
  * Volver al menú en partida: `ESC`.

---

## 3. Cómo compilar y ejecutar

1. Abrir el archivo `minijuego.cpp` en **Embarcadero Dev-C++** (u otro IDE con compilador `g++` para Windows).
2. Presionar **F11** para compilar y ejecutar (o compilar desde consola con `g++ minijuego.cpp -o minijuego.exe -Wall -Wextra`).
3. Para una experiencia óptima y sin pausas de consola al cerrar, ejecutar directamente `minijuego.exe` desde una ventana de consola en Windows.

---

## 4. Video pitch

Enlace del video en YouTube (máx. 3 minutos):  
https://youtube.com/shorts/SlfMWmVD8cE?si=F_HB_QCcaXs5co17

---

## 5. Tabla de pruebas

| N.° | Modo | Acción o entrada | Resultado esperado | Resultado obtenido | ¿Pasó? (Sí / No) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | Menú | Presionar una letra inválida (por ejemplo, `a`) | No escribe la letra, muestra mensaje de error en rojo y mantiene el menú activo | Muestra el mensaje de opción inválida sin cerrarse ni ciclarse | Sí |
| 2 | Menú | Presionar un número fuera de rango (por ejemplo, `9` o `0`) | Muestra aviso de opción inválida y permite elegir entre `1` y `5` | Rechaza el valor fuera de rango y mantiene la navegación activa | Sí |
| 3 | Menú | Navegar con Flechas Arriba/Abajo y presionar `Enter` | Resalta cada opción y entra al modo seleccionado | Cambia la selección y abre el modo correspondiente al pulsar `Enter` | Sí |
| 4 | 1 jugador | Intentar mover `A` contra una pared `#` o borde | El personaje no atraviesa la pared y permanece en su casilla | Bloquea el movimiento en la pared sin salir del mapa | Sí |
| 5 | 1 jugador | Tocar un obstáculo móvil `X` sin escudo activo | Resta 1 vida, actualiza el corazón grande y devuelve a `A` al inicio del nivel | Descuenta una vida y reposiciona al jugador al inicio del nivel | Sí |
| 6 | 1 jugador | Recoger el Power-Up `S` (Escudo) y cruzar sobre `X` | Activa el escudo (6 s), cambia el color de `A` y evita perder vida al tocar `X` | Activa el cronómetro del escudo y no resta vida durante su duración | Sí |
| 7 | 1 jugador | Alcanzar el nivel 10 y dejar pasar 60 segundos | Termina la partida por tiempo agotado y muestra `GAME OVER` esperando `Enter` | Muestra `GAME OVER` al cumplirse los 60 s y espera `Enter` para volver | Sí |
| 8 | 1 jugador | Presionar `ESC` durante un nivel del laberinto | Sale de la partida y regresa al menú principal | Regresa al menú principal inmediatamente | Sí |
| 9 | Duelo | Elegir un mapa, tomar el boost `+` y esperar más de 10 s | Cambia a rojo al tomarlo, muestra cuenta regresiva y vuelve a su color original a los 10 s | Cambia a rojo, cuenta los segundos y vuelve a su color normal al vencer los 10 s | Sí |
| 10 | Duelo | Un jugador choca contra una pared `#` o borde | Queda eliminado y gana el jugador contrario, mostrando el motivo en pantalla final | Declara ganador al rival por choque contra pared y espera `Enter` | Sí |
| 11 | Snake | Comer 10 frutas `*` en el nivel 1 | Sube al nivel 2, reinicia el contador de frutas del nivel, aumenta velocidad y añade obstáculos | Avanza al nivel 2 con mayor velocidad y 4 bloques fijos | Sí |
| 12 | Snake | Chocar contra el borde, un obstáculo o el propio cuerpo | Finaliza la partida y muestra `GAME OVER` con nivel alcanzado y puntaje gigante | Muestra `GAME OVER` con el puntaje y espera `Enter` para volver al menú | Sí |

---

## 6. Ideas para escalar el juego

* **Agregar más niveles o mapas:** Añadir un nivel 11+ en `esParedNivel` y `configurarObstaculos` (o un tercer estilo en `generarBloquesDuelo`) reutilizando las mismas funciones de colisión y renderizado.
* **Guardar récords de forma permanente:** Incorporar manejo de archivos (`fstream`, cuando esté permitido en el curso) para almacenar y cargar el récord histórico entre ejecuciones.
* **Ampliar el duelo a 3 jugadores:** Agregar arreglos unidimensionales para posiciones `px[3]`, `py[3]` y controles adicionales, extendiendo la revisión de colisiones y boost.
* **Nuevos objetos especiales:** Agregar power-ups de velocidad reducida, teletransporte seguro o puntos dobles en laberinto y duelo usando temporizadores con `time(0)`.
* **Uso de matrices en el futuro:** Reemplazar las condiciones geométricas y arreglos paralelos de mapas por arreglos bidimensionales (`int mapa[FILAS][COLUMNAS]`) para cargar o editar niveles de forma más compacta.
