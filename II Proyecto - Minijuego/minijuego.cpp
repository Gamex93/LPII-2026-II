// ============================================================================
// NOMBRE DEL JUEGO : GABO ARCADE
// MODELO           : Modelo A - Laberinto arcade: un jugador, duelo y serpiente
// INTEGRANTES      : Jean Franco (C.I. 33.863.924) y Alexson Martinez (C.I. 33.864.148)
// ASIGNATURA       : Lenguaje de Programacion II (C++) - 2026-II
// ============================================================================

#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <windows.h>
#include <conio.h>

using namespace std;

// --- CONSTANTES GLOBALES PERMITIDAS ---
const int ANCHO_MAPA     = 70;
const int ALTO_MAPA      = 19;
const int ANCHO_SNAKE    = 44;
const int ALTO_SNAKE     = 15;
const int ANCHO_MENU     = 68;
const int ALTO_MENU      = 23;
const int MAX_OBS        = 16;
const int MAX_BLOQUES_D  = 16;
const int MAX_SNAKE      = 120;
const int DURACION_BOOST = 10;

// Codigos de colores para SetConsoleTextAttribute
const int COL_NORMAL   = 7;
const int COL_GRIS     = 8;
const int COL_AZUL     = 9;
const int COL_VERDE    = 10;
const int COL_CELESTE  = 11;
const int COL_ROJO     = 12;
const int COL_MORADO   = 13;
const int COL_AMARILLO = 14;
const int COL_BLANCO   = 15;

// ============================================================================
// PROTOTIPOS DE FUNCIONES
// ============================================================================
void gotoxy(int x, int y);
void color(int c);
void ocultarCursor();
int getOffsetX(int anchoElemento);
int getOffsetY(int altoElemento);
void efectoSonidoFinal(bool victoria);
void esperarSoloEnter();
void dibujarDigitoGrande(int digito, int x, int y, int col);
void dibujarPuntajeGrande(int valor, int x, int y, int col);
void dibujarCorazonGrande(int x, int y, bool lleno);
void dibujarBarraFrutasGrande(int x, int y, int comidas);
void dibujarBannerGameOver(int x, int y);
void dibujarBannerVictoria(int x, int y);
void dibujarBannerGanadorDuelo(int x, int y, int ganador);
void dibujarMarcoCentrado(int ox, int oy, int ancho, int alto, int col);
void dibujarTituloAnimado(int ox, int oy, int faseLuz);
void dibujarOpcionesMenu(int ox, int oy, int seleccionada);
int navegarMenuPrincipal(int recLab, int recSnake, int vicJ1, int vicJ2);
int elegirMapaDuelo();
void mostrarInstrucciones();
void pantallaSalidaAnimada();
void pantallaFinal(int tipo, int valor1, int valor2);

// Modo 1: Un jugador (Laberinto 10 niveles balanceados + Power-Ups)
bool esParedNivel(int x, int y, int nivel);
bool esPuertaNivel(int x, int y, int nivel);
void dibujarNivel(int ox, int oy, int nivel, bool puertaCerrada);
void configurarObstaculos(int nivel, int ox[], int oy[], int odx[], int ody[],
                          int &cantObs, int &velMs);
void moverObstaculos(int mapX, int mapY, int nivel, bool puertaCerrada, bool congelados,
                     int ox[], int oy[], int odx[], int ody[], int cantObs);
void generarPowerUpNivel(int mapX, int mapY, int nivel, int vidas,
                         int &pux, int &puy, int &tipoPU);
void dibujarPowerUp(int mapX, int mapY, int pux, int puy, int tipoPU);
bool jugarNivel(int nivel, int &vidas, int &puntaje);
void modoUnJugador(int &recordNivel);

// Modo 2: Dos jugadores (Duelo con mapas aleatorios)
void generarBloquesDuelo(int mapa, int bx[], int by[], int bw[], int bh[], int &cantBloques);
bool esParedDuelo(int x, int y, int bx[], int by[], int bw[], int bh[], int cantBloques);
void dibujarMapaDuelo(int ox, int oy, int bx[], int by[], int bw[], int bh[], int cantBloques,
                      int mx, int my, int boostX, int boostY, bool boostDisp);
bool boostActivo(time_t inicio);
int jugarDuelo(int mapa, int &motivo, int vicJ1, int vicJ2);
void modoDuelo(int &vicJ1, int &vicJ2);

// Modo 3: Snake (3 niveles)
bool esObstaculoSnake(int x, int y, int nivel);
void dibujarTableroSnake(int ox, int oy, int nivel);
bool chocaConsigo(int cx[], int cy[], int largo);
void generarFruta(int ox, int oy, int cx[], int cy[], int largo, int nivel, int &fx, int &fy);
void modoSnake(int &recordPuntos);

// ============================================================================
// FUNCION PRINCIPAL
// ============================================================================
int main() {
    srand(static_cast<unsigned int>(time(0))); // Semilla aleatoria
    ocultarCursor();                           // Evita cursor parpadeante

    int opcion = 0;
    int recordLaberinto = 0;
    int recordSnake = 0;
    int victoriasJ1 = 0;
    int victoriasJ2 = 0;

    // Ciclo principal del menu con do-while y switch
    do {
        opcion = navegarMenuPrincipal(recordLaberinto, recordSnake, victoriasJ1, victoriasJ2);

        switch (opcion) {
            case 1:
                modoUnJugador(recordLaberinto);
                break;
            case 2:
                modoDuelo(victoriasJ1, victoriasJ2);
                break;
            case 3:
                modoSnake(recordSnake);
                break;
            case 4:
                mostrarInstrucciones();
                break;
            case 5:
                pantallaSalidaAnimada();
                break;
        }
    } while (opcion != 5);

    system("cls");
    return 0;
}

// ============================================================================
// UTILIDADES DE CONSOLA, CENTRADO DINAMICO Y GRAFICOS GIGANTES
// ============================================================================

// Que hace: Mueve el cursor de la consola a la coordenada (x, y).
// Recibe: Coordenada horizontal x y vertical y.
// Retorna: Nada (void).
void gotoxy(int x, int y) {
    COORD posicion;
    posicion.X = x;
    posicion.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posicion);
}

// Que hace: Cambia el color del texto en consola usando SetConsoleTextAttribute.
// Recibe: Codigo entero del color c.
// Retorna: Nada (void).
void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// Que hace: Oculta el cursor parpadeante de la consola para evitar lineas blancas.
// Recibe: Nada.
// Retorna: Nada (void).
void ocultarCursor() {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    cci.dwSize = 10;
    cci.bVisible = FALSE;
    SetConsoleCursorInfo(hCon, &cci);
}

// Que hace: Calcula la coordenada X inicial para centrar un bloque segun la ventana.
// Recibe: Ancho del elemento a centrar en columnas.
// Retorna: Coordenada X inicial (>= 0).
int getOffsetX(int anchoElemento) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    int anchoVentana = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int offset = (anchoVentana - anchoElemento) / 2;
    return (offset > 0) ? offset : 0;
}

// Que hace: Calcula la coordenada Y inicial para centrar un bloque segun la ventana.
// Recibe: Alto del elemento a centrar en filas.
// Retorna: Coordenada Y inicial (>= 0).
int getOffsetY(int altoElemento) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    int altoVentana = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    int offset = (altoVentana - altoElemento) / 2;
    return (offset > 0) ? offset : 0;
}

// Que hace: Reproduce un tono breve solo al finalizar una partida (sin lag en juego).
// Recibe: booleano victoria (true para tono alegre, false para tono grave).
// Retorna: Nada (void).
void efectoSonidoFinal(bool victoria) {
    if (victoria) {
        Beep(659, 60);
        Beep(880, 90);
    } else {
        Beep(220, 90);
        Beep(160, 140);
    }
}

// Que hace: Limpia teclas pendientes y espera EXCLUSIVAMENTE la tecla ENTER (13).
// Recibe: Nada.
// Retorna: Nada (void).
void esperarSoloEnter() {
    while (kbhit()) getch(); // Descarta teclas residuales
    int tecla = 0;
    do {
        tecla = getch();
        if (tecla == 0 || tecla == 224) {
            getch(); // Descarta segundo codigo de flechas
            tecla = 0;
        }
    } while (tecla != 13);
}

// Que hace: Dibuja un digito del 0 al 9 en fuente arcade gruesa de 5x4 caracteres.
// Recibe: digito (0..9), posicion (x, y) y color col.
// Retorna: Nada (void).
void dibujarDigitoGrande(int digito, int x, int y, int col) {
    color(col);
    switch (digito) {
        case 0:
            gotoxy(x, y);     cout << " ### ";
            gotoxy(x, y + 1); cout << "#   #";
            gotoxy(x, y + 2); cout << "#   #";
            gotoxy(x, y + 3); cout << " ### ";
            break;
        case 1:
            gotoxy(x, y);     cout << "  #  ";
            gotoxy(x, y + 1); cout << " ##  ";
            gotoxy(x, y + 2); cout << "  #  ";
            gotoxy(x, y + 3); cout << " ### ";
            break;
        case 2:
            gotoxy(x, y);     cout << " ### ";
            gotoxy(x, y + 1); cout << "   # ";
            gotoxy(x, y + 2); cout << " ##  ";
            gotoxy(x, y + 3); cout << "#####";
            break;
        case 3:
            gotoxy(x, y);     cout << "#### ";
            gotoxy(x, y + 1); cout << "  ## ";
            gotoxy(x, y + 2); cout << "   # ";
            gotoxy(x, y + 3); cout << "#### ";
            break;
        case 4:
            gotoxy(x, y);     cout << "#  # ";
            gotoxy(x, y + 1); cout << "#####";
            gotoxy(x, y + 2); cout << "   # ";
            gotoxy(x, y + 3); cout << "   # ";
            break;
        case 5:
            gotoxy(x, y);     cout << "#####";
            gotoxy(x, y + 1); cout << "#### ";
            gotoxy(x, y + 2); cout << "   # ";
            gotoxy(x, y + 3); cout << "#### ";
            break;
        case 6:
            gotoxy(x, y);     cout << " ### ";
            gotoxy(x, y + 1); cout << "#### ";
            gotoxy(x, y + 2); cout << "#   #";
            gotoxy(x, y + 3); cout << " ### ";
            break;
        case 7:
            gotoxy(x, y);     cout << "#####";
            gotoxy(x, y + 1); cout << "   # ";
            gotoxy(x, y + 2); cout << "  #  ";
            gotoxy(x, y + 3); cout << " #   ";
            break;
        case 8:
            gotoxy(x, y);     cout << " ### ";
            gotoxy(x, y + 1); cout << " ### ";
            gotoxy(x, y + 2); cout << "#   #";
            gotoxy(x, y + 3); cout << " ### ";
            break;
        case 9:
            gotoxy(x, y);     cout << " ### ";
            gotoxy(x, y + 1); cout << "#   #";
            gotoxy(x, y + 2); cout << " ####";
            gotoxy(x, y + 3); cout << " ### ";
            break;
    }
    color(COL_NORMAL);
}

// Que hace: Dibuja un puntaje de 4 digitos en fuente gigante de bloque (23 cols).
// Recibe: valor numerico, coordenadas (x, y) y color col.
// Retorna: Nada (void).
void dibujarPuntajeGrande(int valor, int x, int y, int col) {
    if (valor < 0) valor = 0;
    if (valor > 9999) valor = 9999;

    int d1 = (valor / 1000) % 10;
    int d2 = (valor / 100) % 10;
    int d3 = (valor / 10) % 10;
    int d4 = valor % 10;

    dibujarDigitoGrande(d1, x,      y, col);
    dibujarDigitoGrande(d2, x + 6,  y, col);
    dibujarDigitoGrande(d3, x + 12, y, col);
    dibujarDigitoGrande(d4, x + 18, y, col);
}

// Que hace: Dibuja un corazon grande de 7x4 caracteres (rojo si lleno, gris si vacio).
// Recibe: Coordenadas (x, y) y estado booleano lleno.
// Retorna: Nada (void).
void dibujarCorazonGrande(int x, int y, bool lleno) {
    color(lleno ? COL_ROJO : COL_GRIS);
    gotoxy(x, y);     cout << " ## ## ";
    gotoxy(x, y + 1); cout << "#######";
    gotoxy(x, y + 2); cout << " ##### ";
    gotoxy(x, y + 3); cout << "   #   ";
    color(COL_NORMAL);
}

// Que hace: Dibuja una barra de progreso gigante de 4 filas para las 10 frutas de Snake.
// Recibe: Coordenadas (x, y) y cantidad de frutas comidas (0..10).
// Retorna: Nada (void).
void dibujarBarraFrutasGrande(int x, int y, int comidas) {
    color(COL_AMARILLO);
    gotoxy(x, y);
    cout << "+=== FRUTAS: " << setw(2) << comidas << "/10 =============+";

    for (int fila = 1; fila <= 2; fila++) {
        gotoxy(x, y + fila);
        color(COL_AMARILLO); cout << "| ";
        for (int f = 0; f < 10; f++) {
            if (f < comidas) {
                color(COL_ROJO);
                cout << "## ";
            } else {
                color(COL_GRIS);
                cout << ":: ";
            }
        }
        color(COL_AMARILLO); cout << "|";
    }

    gotoxy(x, y + 3);
    color(COL_AMARILLO);
    cout << "+===============================+";
    color(COL_NORMAL);
}

// Que hace: Dibuja el banner ASCII gigante de GAME OVER en color rojo (44 cols).
// Recibe: Coordenadas iniciales (x, y).
// Retorna: Nada (void).
void dibujarBannerGameOver(int x, int y) {
    color(COL_ROJO);
    gotoxy(x, y);     cout << "  ___   _   __  __ ___    _____   _____ ___ ";
    gotoxy(x, y + 1); cout << " / __| /_\\ |  \\/  | __|  / _ \\ \\ / / __| _ \\";
    gotoxy(x, y + 2); cout << "| (_ |/ _ \\| |\\/| | _|  | (_) \\ V /| _||   /";
    gotoxy(x, y + 3); cout << " \\___/_/ \\_\\_|  |_|___|  \\___/ \\_/ |___|_|_\\";
    color(COL_NORMAL);
}

// Que hace: Dibuja el banner ASCII gigante de VICTORIA en color verde (40 cols).
// Recibe: Coordenadas iniciales (x, y).
// Retorna: Nada (void).
void dibujarBannerVictoria(int x, int y) {
    color(COL_VERDE);
    gotoxy(x, y);     cout << "__   _____ ___ _____ ___  ___ ___   _   ";
    gotoxy(x, y + 1); cout << "\\ \\ / /_ _/ __|_   _/ _ \\| _ \\_ _| /_\\  ";
    gotoxy(x, y + 2); cout << " \\ V / | | (__  | || (_) |   /| | / _ \\ ";
    gotoxy(x, y + 3); cout << "  \\_/ |___\\___| |_| \\___/|_|_\\___/_/ \\_\\";
    color(COL_NORMAL);
}

// Que hace: Dibuja el banner ASCII gigante del ganador del Duelo (J1 o J2).
// Recibe: Coordenadas (x, y) y numero de ganador (1 o 2).
// Retorna: Nada (void).
void dibujarBannerGanadorDuelo(int x, int y, int ganador) {
    color(ganador == 1 ? COL_VERDE : COL_CELESTE);
    if (ganador == 1) {
        gotoxy(x, y);     cout << "  ___   _   _  _   _   ___   ___  ___    _ ";
        gotoxy(x, y + 1); cout << " / __| /_\\ | \\| | /_\\ |   \\ / _ \\| _ \\  / |";
        gotoxy(x, y + 2); cout << "| (_ |/ _ \\| .` |/ _ \\| |) | (_) |   /  | |";
        gotoxy(x, y + 3); cout << " \\___/_/ \\_\\_|\\_/_/ \\_\\___/ \\___/|_|_\\  |_|";
    } else {
        gotoxy(x, y);     cout << "  ___   _   _  _   _   ___   ___  ___   ___ ";
        gotoxy(x, y + 1); cout << " / __| /_\\ | \\| | /_\\ |   \\ / _ \\| _ \\ |_  )";
        gotoxy(x, y + 2); cout << "| (_ |/ _ \\| .` |/ _ \\| |) | (_) |   /  / / ";
        gotoxy(x, y + 3); cout << " \\___/_/ \\_\\_|\\_/_/ \\_\\___/ \\___/|_|_\\ /___|";
    }
    color(COL_NORMAL);
}

// Que hace: Dibuja un marco decorativo centrado en la posicion (ox, oy).
// Recibe: Coordenadas (ox, oy), ancho, alto y color col.
// Retorna: Nada (void).
void dibujarMarcoCentrado(int ox, int oy, int ancho, int alto, int col) {
    color(col);
    gotoxy(ox, oy);
    cout << "+";
    for (int i = 0; i < ancho - 2; i++) cout << "=";
    cout << "+";

    for (int j = 1; j < alto - 1; j++) {
        gotoxy(ox, oy + j); cout << "|";
        gotoxy(ox + ancho - 1, oy + j); cout << "|";
    }

    gotoxy(ox, oy + alto - 1);
    cout << "+";
    for (int i = 0; i < ancho - 2; i++) cout << "=";
    cout << "+";
    color(COL_NORMAL);
}

// Que hace: Dibuja el titulo ASCII 'GABO ARCADE' con barrido de luz centrado.
// Recibe: Coordenadas base (ox, oy) del marco y faseLuz actual.
// Retorna: Nada (void).
void dibujarTituloAnimado(int ox, int oy, int faseLuz) {
    const char* linea0 = "  ___   _   ___  ___     _   ___  ___   _   ___  ___ ";
    const char* linea1 = " / __| /_\\ | _ )/ _ \\   /_\\ | _ \\/ __| /_\\ |   \\| __|";
    const char* linea2 = "| (_ |/ _ \\| _ \\ (_) | / _ \\|   / (__ / _ \\| |) | _| ";
    const char* linea3 = " \\___/_/ \\_\\___/\\___/ /_/ \\_\\_|_\\\\___/_/ \\_\\___/|___|";

    int inicioX = ox + 7;
    for (int col = 0; col < 53; col++) {
        int dist = abs(col - faseLuz);
        if (dist <= 1) color(COL_BLANCO);
        else if (dist <= 3) color(COL_AMARILLO);
        else if (dist <= 6) color(COL_CELESTE);
        else color(COL_AZUL);

        gotoxy(inicioX + col, oy + 2); cout << linea0[col];
        gotoxy(inicioX + col, oy + 3); cout << linea1[col];
        gotoxy(inicioX + col, oy + 4); cout << linea2[col];
        gotoxy(inicioX + col, oy + 5); cout << linea3[col];
    }
    color(COL_NORMAL);
}

// Que hace: Dibuja las 5 opciones del menu principal centradas dentro del marco.
// Recibe: Coordenadas (ox, oy) del marco y opcion seleccionada (1..5).
// Retorna: Nada (void).
void dibujarOpcionesMenu(int ox, int oy, int seleccionada) {
    const char* textos[5] = {
        "1. UN JUGADOR    - Laberinto (10 niveles)",
        "2. DOS JUGADORES - Duelo (Mapas random)  ",
        "3. THE SNAKE     - Clasico (3 niveles)   ",
        "4. INSTRUCCIONES y controles             ",
        "5. SALIR                                 "
    };

    for (int i = 0; i < 5; i++) {
        int y = oy + 9 + i * 2;
        gotoxy(ox + 9, y);
        if (seleccionada == i + 1) {
            color(COL_AMARILLO);
            cout << ">> [ " << textos[i] << " ] <<";
        } else {
            color(COL_NORMAL);
            cout << "     " << textos[i] << "     ";
        }
    }
    color(COL_NORMAL);
}

// Que hace: Controla el menu principal centrado con animacion, flechas y validacion.
// Recibe: Records de la sesion (laberinto, snake y victorias de duelo).
// Retorna: Opcion valida elegida (1 a 5).
int navegarMenuPrincipal(int recLab, int recSnake, int vicJ1, int vicJ2) {
    system("cls");
    ocultarCursor();
    int ox = getOffsetX(ANCHO_MENU);
    int oy = getOffsetY(ALTO_MENU + 2);

    dibujarMarcoCentrado(ox, oy, ANCHO_MENU, ALTO_MENU, COL_CELESTE);

    color(COL_GRIS);
    gotoxy(ox + 15, oy + 7);  cout << "--- Laberinto  |  Duelo  |  Snake ---";
    gotoxy(ox + 8,  oy + 19); cout << "Usa [Flechas] + [ENTER] o presiona [1-5] directamente";

    gotoxy(ox + 2, oy + ALTO_MENU);
    cout << "Record sesion -> Laberinto: Nv " << recLab
         << " | Snake: " << recSnake << " pts"
         << " | Duelo: J1(" << vicJ1 << ")-J2(" << vicJ2 << ")";
    color(COL_NORMAL);

    int seleccionada = 1;
    int faseLuz = 0;
    dibujarOpcionesMenu(ox, oy, seleccionada);

    while (true) {
        dibujarTituloAnimado(ox, oy, faseLuz);
        faseLuz++;
        if (faseLuz > 62) faseLuz = -8;

        if (kbhit()) {
            int tecla = getch();
            gotoxy(ox + 8, oy + 20); cout << "                                                    ";

            if (tecla == 0 || tecla == 224) {
                tecla = getch();
                if (tecla == 72) {
                    seleccionada = (seleccionada == 1) ? 5 : seleccionada - 1;
                    dibujarOpcionesMenu(ox, oy, seleccionada);
                } else if (tecla == 80) {
                    seleccionada = (seleccionada == 5) ? 1 : seleccionada + 1;
                    dibujarOpcionesMenu(ox, oy, seleccionada);
                } else {
                    color(COL_ROJO);
                    gotoxy(ox + 13, oy + 20); cout << "Tecla no valida. Use Flechas Arriba/Abajo.";
                    color(COL_NORMAL);
                }
            } else if (tecla == 13) {
                return seleccionada;
            } else if (tecla >= '1' && tecla <= '5') {
                return tecla - '0';
            } else if (tecla == 'w' || tecla == 'W') {
                seleccionada = (seleccionada == 1) ? 5 : seleccionada - 1;
                dibujarOpcionesMenu(ox, oy, seleccionada);
            } else if (tecla == 's' || tecla == 'S') {
                seleccionada = (seleccionada == 5) ? 1 : seleccionada + 1;
                dibujarOpcionesMenu(ox, oy, seleccionada);
            } else {
                color(COL_ROJO);
                gotoxy(ox + 8, oy + 20); cout << "Opcion invalida: use Flechas/Enter o numeros 1 al 5.";
                color(COL_NORMAL);
            }
        }
        Sleep(40);
    }
}

// Que hace: Interfaz mejorada y animada para elegir el estilo de mapa del Duelo.
// Recibe: Nada.
// Retorna: 1 o 2 segun el mapa elegido, o 0 si presiono ESC.
int elegirMapaDuelo() {
    system("cls");
    ocultarCursor();
    int ox = getOffsetX(ANCHO_MENU);
    int oy = getOffsetY(ALTO_MENU);
    dibujarMarcoCentrado(ox, oy, ANCHO_MENU, ALTO_MENU, COL_CELESTE);

    color(COL_AMARILLO);
    gotoxy(ox + 16, oy + 7); cout << "=== SELECCIONA ESTILO DE DUELO ===";
    color(COL_GRIS);
    gotoxy(ox + 12, oy + 19); cout << "Flechas Izq/Der + [ENTER], [1-2] o [ESC]";
    color(COL_NORMAL);

    int sel = 1;
    int faseLuz = 0;

    while (true) {
        dibujarTituloAnimado(ox, oy, faseLuz);
        faseLuz++;
        if (faseLuz > 62) faseLuz = -8;

        int c1 = (sel == 1) ? COL_AMARILLO : COL_GRIS;
        dibujarMarcoCentrado(ox + 4, oy + 9, 28, 9, c1);
        color(sel == 1 ? COL_AMARILLO : COL_NORMAL);
        gotoxy(ox + 7, oy + 11); cout << "[1] COLISEO RANDOM";
        color(COL_GRIS);
        gotoxy(ox + 6, oy + 13); cout << "Obstaculos simetricos";
        gotoxy(ox + 6, oy + 14); cout << "aleatorios. Meta abajo";
        gotoxy(ox + 6, oy + 15); cout << "y Boost (+) al centro.";

        int c2 = (sel == 2) ? COL_AMARILLO : COL_GRIS;
        dibujarMarcoCentrado(ox + 36, oy + 9, 28, 9, c2);
        color(sel == 2 ? COL_AMARILLO : COL_NORMAL);
        gotoxy(ox + 38, oy + 11); cout << "[2] BIFURCACION RANDOM";
        color(COL_GRIS);
        gotoxy(ox + 38, oy + 13); cout << "Muros cruzados al azar.";
        gotoxy(ox + 38, oy + 14); cout << "Meta en el centro y";
        gotoxy(ox + 38, oy + 15); cout << "Boost (+) abajo.";
        color(COL_NORMAL);

        if (kbhit()) {
            int tecla = getch();
            gotoxy(ox + 14, oy + 20); cout << "                                        ";

            if (tecla == 0 || tecla == 224) {
                tecla = getch();
                if (tecla == 75 || tecla == 77 || tecla == 72 || tecla == 80) {
                    sel = (sel == 1) ? 2 : 1;
                }
            } else if (tecla == 13) {
                return sel;
            } else if (tecla == '1' || tecla == '2') {
                return tecla - '0';
            } else if (tecla == 27) {
                return 0;
            } else {
                color(COL_ROJO);
                gotoxy(ox + 17, oy + 20); cout << "Opcion invalida: elija mapa 1 o 2.";
                color(COL_NORMAL);
            }
        }
        Sleep(40);
    }
}

// Que hace: Muestra la pantalla de despedida centrada con el titulo iluminandose.
// Recibe: Nada.
// Retorna: Nada (void).
void pantallaSalidaAnimada() {
    system("cls");
    ocultarCursor();
    int ox = getOffsetX(ANCHO_MENU);
    int oy = getOffsetY(ALTO_MENU);
    dibujarMarcoCentrado(ox, oy, ANCHO_MENU, ALTO_MENU, COL_CELESTE);

    color(COL_AMARILLO);
    gotoxy(ox + 18, oy + 8);  cout << "GRACIAS POR JUGAR GABO ARCADE!";
    color(COL_GRIS);
    gotoxy(ox + 22, oy + 11); cout << "--- DESARROLLADO POR ---";
    color(COL_BLANCO);
    gotoxy(ox + 18, oy + 13); cout << "Jean Franco      - 33.863.924";
    gotoxy(ox + 18, oy + 14); cout << "Alexson Martinez - 33.864.148";
    color(COL_CELESTE);
    gotoxy(ox + 16, oy + 16); cout << "I.U.P. Santiago Marino - LPII 2026-II";
    color(COL_AMARILLO);
    gotoxy(ox + 16, oy + 19); cout << ">>> Presione [ENTER] para salir <<<";
    color(COL_NORMAL);

    efectoSonidoFinal(true);

    while (kbhit()) getch();
    int faseLuz = 0;
    while (true) {
        dibujarTituloAnimado(ox, oy, faseLuz);
        faseLuz++;
        if (faseLuz > 62) faseLuz = -8;

        if (kbhit()) {
            int tecla = getch();
            if (tecla == 0 || tecla == 224) getch();
            else if (tecla == 13) break;
        }
        Sleep(40);
    }
}

// Que hace: Muestra las reglas, controles y power-ups centrados en la consola.
// Recibe: Nada.
// Retorna: Nada (void).
void mostrarInstrucciones() {
    system("cls");
    ocultarCursor();
    int ox = getOffsetX(ANCHO_MENU);
    int oy = getOffsetY(ALTO_MENU);
    dibujarMarcoCentrado(ox, oy, ANCHO_MENU, ALTO_MENU, COL_CELESTE);

    color(COL_AMARILLO);
    gotoxy(ox + 17, oy + 2);  cout << "=== INSTRUCCIONES Y CONTROLES ===";

    color(COL_CELESTE);
    gotoxy(ox + 4, oy + 4);   cout << "[1] UN JUGADOR (LABERINTO - 10 NIVELES):";
    color(COL_NORMAL);
    gotoxy(ox + 6, oy + 5);   cout << "WASD o Flechas. Llega a M evitando patrullas X y puertas (=).";
    gotoxy(ox + 6, oy + 6);   cout << "Power-Ups: [S] Escudo 6s | [C] Congela X 5s | [+] +1 Vida.";
    gotoxy(ox + 6, oy + 7);   cout << "Tienes 3 corazones. Nivel 10 tiene limite de 60 segundos.";

    color(COL_CELESTE);
    gotoxy(ox + 4, oy + 9);   cout << "[2] DOS JUGADORES (DUELO - MAPAS ALEATORIOS):";
    color(COL_NORMAL);
    gotoxy(ox + 6, oy + 10);  cout << "J1 (Verde): W A S D  |  J2 (Celeste): Flechas.";
    gotoxy(ox + 6, oy + 11);  cout << "Gana quien llegue a M o sobreviva (pared elimina).";
    gotoxy(ox + 6, oy + 12);  cout << "Boost (+): 10s en ROJO para eliminar al rival al tocarlo.";

    color(COL_CELESTE);
    gotoxy(ox + 4, oy + 14);  cout << "[3] THE SNAKE (3 NIVELES):";
    color(COL_NORMAL);
    gotoxy(ox + 6, oy + 15);  cout << "WASD o Flechas. Come 10 frutas (*) por nivel para subir.";
    gotoxy(ox + 6, oy + 16);  cout << "Mas velocidad y obstaculos cada nivel. No choques!";

    color(COL_AMARILLO);
    gotoxy(ox + 8, oy + 19);  cout << "En cualquier modo presiona [ESC] para volver al menu.";
    color(COL_GRIS);
    gotoxy(ox + 17, oy + ALTO_MENU); cout << "Presione [ENTER] para regresar...";
    color(COL_NORMAL);
    esperarSoloEnter();
}

// Que hace: Muestra pantalla de Victoria, Duelo o GAME OVER perfectamente centrada.
// Recibe: tipo (1=VicLab, 2=DerLab, 3=Duelo, 4=VicSnake, 5=DerSnake), valor1, valor2.
// Retorna: Nada (void).
void pantallaFinal(int tipo, int valor1, int valor2) {
    system("cls");
    ocultarCursor();
    int ox = getOffsetX(ANCHO_MENU);
    int oy = getOffsetY(ALTO_MENU);

    bool esDerrota = (tipo == 2 || tipo == 5);
    int colMarco = esDerrota ? COL_ROJO : (tipo == 3 ? (valor1 == 1 ? COL_VERDE : COL_CELESTE) : COL_VERDE);
    dibujarMarcoCentrado(ox, oy, ANCHO_MENU, ALTO_MENU, colMarco);

    if (tipo == 1) {
        efectoSonidoFinal(true);
        dibujarBannerVictoria(ox + 14, oy + 2);
        color(COL_BLANCO);
        gotoxy(ox + 14, oy + 8);  cout << "Superaste los 10 niveles del Laberinto!";
        color(COL_GRIS);
        gotoxy(ox + 27, oy + 10); cout << "PUNTAJE FINAL:";
        dibujarPuntajeGrande(valor2, ox + 22, oy + 12, COL_AMARILLO);
    } else if (tipo == 2) {
        efectoSonidoFinal(false);
        dibujarBannerGameOver(ox + 12, oy + 2);
        color(COL_BLANCO);
        gotoxy(ox + 16, oy + 8);  cout << "Laberinto - Nivel alcanzado: " << setw(2) << valor1 << " / 10";
        color(COL_GRIS);
        gotoxy(ox + 27, oy + 10); cout << "PUNTAJE FINAL:";
        dibujarPuntajeGrande(valor2, ox + 22, oy + 12, COL_ROJO);
    } else if (tipo == 3) {
        efectoSonidoFinal(true);
        dibujarBannerGanadorDuelo(ox + 12, oy + 2, valor1);
        color(COL_AMARILLO);
        gotoxy(ox + 21, oy + 8);  cout << "*** CAMPEON DEL DUELO ***";
        color(COL_BLANCO);
        if (valor2 == 1) {
            gotoxy(ox + 16, oy + 11); cout << "Motivo: Llego primero a la meta (M).";
        } else if (valor2 == 2) {
            gotoxy(ox + 14, oy + 11); cout << "Motivo: El rival choco contra una pared.";
        } else if (valor2 == 3) {
            gotoxy(ox + 13, oy + 11); cout << "Motivo: Elimino al rival usando el BOOST!";
        }
        color(COL_GRIS);
        gotoxy(ox + 20, oy + 14); cout << "Victoria sumada al marcador!";
    } else if (tipo == 4) {
        efectoSonidoFinal(true);
        dibujarBannerVictoria(ox + 14, oy + 2);
        color(COL_BLANCO);
        gotoxy(ox + 17, oy + 8);  cout << "Completaste los 3 niveles de Snake!";
        color(COL_GRIS);
        gotoxy(ox + 27, oy + 10); cout << "PUNTAJE FINAL:";
        dibujarPuntajeGrande(valor1, ox + 22, oy + 12, COL_VERDE);
    } else if (tipo == 5) {
        efectoSonidoFinal(false);
        dibujarBannerGameOver(ox + 12, oy + 2);
        color(COL_BLANCO);
        gotoxy(ox + 17, oy + 8);  cout << "The Snake - Nivel alcanzado: " << valor2 << " / 3";
        color(COL_GRIS);
        gotoxy(ox + 27, oy + 10); cout << "PUNTAJE FINAL:";
        dibujarPuntajeGrande(valor1, ox + 22, oy + 12, COL_ROJO);
    }

    color(COL_AMARILLO);
    gotoxy(ox + 12, oy + 19); cout << ">>> Presione [ENTER] para volver al menu <<<";
    color(COL_NORMAL);
    esperarSoloEnter();
}

// ============================================================================
// MODO 1: UN JUGADOR (LABERINTO DE 10 NIVELES BALANCEADOS + PATRULLAS REALES)
// ============================================================================

// Que hace: Determina si una coordenada (x, y) corresponde a una pared en un nivel.
// Recibe: Coordenadas internas x (1..ANCHO_MAPA), y (1..ALTO_MAPA) y numero de nivel.
// Retorna: true si hay pared, false si esta libre.
bool esParedNivel(int x, int y, int nivel) {
    if (x == 1 || x == ANCHO_MAPA || y == 1 || y == ALTO_MAPA) return true;

    switch (nivel) {
        case 1:
            // Tutorial: serpentina vertical obligatoria con desvios (sin atajos)
            if (x == 14 && y >= 2 && y <= 15) return true;
            if (x == 28 && y >= 5 && y <= 18) return true;
            if (x == 42 && y >= 2 && y <= 15) return true;
            if (x == 56 && y >= 5 && y <= 18) return true;
            if (y == 9  && x >= 2  && x <= 10) return true;
            if (y == 10 && x >= 18 && x <= 28) return true;
            if (y == 8  && x >= 29 && x <= 38) return true;
            if (y == 11 && x >= 46 && x <= 56) return true;
            if (y == 9  && x >= 57 && x <= 65) return true;
            break;
        case 2:
            // 5 camaras verticales obligatorias (enemigos barren HORIZONTAL)
            if (x == 15 && y >= 2 && y <= 15) return true;
            if (x == 30 && y >= 5 && y <= 18) return true;
            if (x == 45 && y >= 2 && y <= 15) return true;
            if (x == 58 && y >= 5 && y <= 18) return true;
            break;
        case 3:
            // 4 corredores horizontales obligatorios (enemigos barren VERTICAL)
            if (y == 6  && x >= 2 && x <= 64) return true;
            if (y == 11 && x >= 7 && x <= 69) return true;
            if (y == 15 && x >= 2 && x <= 64) return true;
            break;
        case 4:
            // 5 camaras con estrechamientos + 8 enemigos HORIZONTALES (sin atajos)
            if (x == 14 && y >= 2 && y <= 15) return true;
            if (x == 28 && y >= 5 && y <= 18) return true;
            if (x == 42 && y >= 2 && y <= 15) return true;
            if (x == 56 && y >= 5 && y <= 18) return true;
            if (y == 8  && x >= 2  && x <= 9)  return true;
            if (y == 12 && x >= 20 && x <= 27) return true;
            if (y == 7  && x >= 34 && x <= 41) return true;
            if (y == 13 && x >= 43 && x <= 51) return true;
            break;
        case 5:
            // 5 carriles horizontales estrechos + 10 enemigos VERTICALES
            if (y == 5  && x >= 2 && x <= 65) return true;
            if (y == 9  && x >= 6 && x <= 69) return true;
            if (y == 13 && x >= 2 && x <= 65) return true;
            if (y == 16 && x >= 6 && x <= 69) return true;
            break;
        case 6:
            // 6 camaras verticales + 1 puerta sincronizada + 11 enemigos HORIZONTALES
            if (x == 12 && y >= 2 && y <= 15) return true;
            if (x == 24 && y >= 5 && y <= 18) return true;
            if (x == 36 && y >= 2 && y <= 15) return true;
            if (x == 48 && y >= 5 && y <= 18) return true;
            if (x == 60 && y >= 2 && y <= 15) return true;
            break;
        case 7:
            // 5 carriles horizontales + 2 puertas + 11 enemigos VERTICALES rapidos
            if (y == 5  && x >= 2 && x <= 65) return true;
            if (y == 9  && x >= 6 && x <= 69) return true;
            if (y == 13 && x >= 2 && x <= 65) return true;
            if (y == 16 && x >= 6 && x <= 69) return true;
            break;
        case 8:
            // 7 camaras verticales densas + 2 puertas + 12 enemigos HORIZONTALES
            if (x == 10 && y >= 2 && y <= 15) return true;
            if (x == 20 && y >= 5 && y <= 18) return true;
            if (x == 30 && y >= 2 && y <= 15) return true;
            if (x == 40 && y >= 5 && y <= 18) return true;
            if (x == 50 && y >= 2 && y <= 15) return true;
            if (x == 60 && y >= 5 && y <= 18) return true;
            break;
        case 9:
            // 5 carriles horizontales extremos + 2 puertas + 14 enemigos VERTICALES
            if (y == 5  && x >= 2 && x <= 65) return true;
            if (y == 9  && x >= 6 && x <= 69) return true;
            if (y == 13 && x >= 2 && x <= 65) return true;
            if (y == 16 && x >= 6 && x <= 69) return true;
            break;
        case 10:
            // FINAL BOSS: 8 camaras estrechas + 3 puertas + 15 enemigos HORIZONTALES (65ms)
            if (x == 9  && y >= 2 && y <= 15) return true;
            if (x == 18 && y >= 5 && y <= 18) return true;
            if (x == 27 && y >= 2 && y <= 15) return true;
            if (x == 36 && y >= 5 && y <= 18) return true;
            if (x == 45 && y >= 2 && y <= 15) return true;
            if (x == 54 && y >= 5 && y <= 18) return true;
            if (x == 62 && y >= 2 && y <= 15) return true;
            break;
    }
    return false;
}

// Que hace: Indica si la casilla (x, y) pertenece a una puerta temporal en el nivel.
// Recibe: Coordenadas internas x, y y numero de nivel.
// Retorna: true si es casilla de puerta, false en caso contrario.
bool esPuertaNivel(int x, int y, int nivel) {
    if (nivel == 6 && x == 60 && y >= 16 && y <= 18) return true;
    if (nivel == 7 && ((y == 9 && x >= 2 && x <= 5) || (y == 16 && x >= 2 && x <= 5))) return true;
    if (nivel == 8 && ((x == 30 && y >= 16 && y <= 18) || (x == 60 && y >= 2 && y <= 4))) return true;
    if (nivel == 9 && ((y == 13 && x >= 66 && x <= 69) || (y == 16 && x >= 2 && x <= 5))) return true;
    if (nivel == 10 && ((x == 27 && y >= 16 && y <= 18) ||
                        (x == 45 && y >= 16 && y <= 18) ||
                        (x == 62 && y >= 16 && y <= 18))) return true;
    return false;
}

// Que hace: Dibuja las paredes con borde diferenciado, puertas y meta (M).
// Recibe: Coordenadas base (ox, oy), numero de nivel y estado de la puerta.
// Retorna: Nada (void).
void dibujarNivel(int ox, int oy, int nivel, bool puertaCerrada) {
    for (int y = 1; y <= ALTO_MAPA; y++) {
        for (int x = 1; x <= ANCHO_MAPA; x++) {
            gotoxy(ox + x, oy + y);
            if (x == 1 || x == ANCHO_MAPA || y == 1 || y == ALTO_MAPA) {
                color(COL_CELESTE);
                if ((x == 1 || x == ANCHO_MAPA) && (y == 1 || y == ALTO_MAPA)) cout << "+";
                else if (y == 1 || y == ALTO_MAPA) cout << "=";
                else cout << "|";
            } else if (esParedNivel(x, y, nivel)) {
                color(COL_GRIS);
                cout << "#";
            } else if (esPuertaNivel(x, y, nivel)) {
                if (puertaCerrada) {
                    color(COL_AMARILLO);
                    cout << "=";
                } else {
                    cout << " ";
                }
            }
        }
    }
    color(COL_AMARILLO);
    gotoxy(ox + ANCHO_MAPA - 1, oy + ALTO_MAPA - 1);
    cout << "M";
    color(COL_NORMAL);
}

// Que hace: Configura patrullas PERPENDICULARES a cada pasillo para reto real.
// Recibe: nivel, arreglos ox/oy/odx/ody, y referencias a cantObs y velMs.
// Retorna: Nada (void).
void configurarObstaculos(int nivel, int ox[], int oy[], int odx[], int ody[],
                          int &cantObs, int &velMs) {
    cantObs = 0;
    velMs = 160;

    if (nivel == 1) {
        cantObs = 0;
    } else if (nivel == 2) {
        // Barrido HORIZONTAL en cada camara vertical
        cantObs = 6; velMs = 150;
        ox[0] = 8;  oy[0] = 9;  odx[0] = 1;  ody[0] = 0;
        ox[1] = 22; oy[1] = 10; odx[1] = -1; ody[1] = 0;
        ox[2] = 38; oy[2] = 7;  odx[2] = 1;  ody[2] = 0;
        ox[3] = 35; oy[3] = 13; odx[3] = -1; ody[3] = 0;
        ox[4] = 52; oy[4] = 10; odx[4] = 1;  ody[4] = 0;
        ox[5] = 64; oy[5] = 11; odx[5] = -1; ody[5] = 0;
    } else if (nivel == 3) {
        // Barrido VERTICAL en cada corredor horizontal
        cantObs = 7; velMs = 140;
        ox[0] = 22; oy[0] = 3;  odx[0] = 0; ody[0] = 1;
        ox[1] = 48; oy[1] = 5;  odx[1] = 0; ody[1] = -1;
        ox[2] = 50; oy[2] = 8;  odx[2] = 0; ody[2] = 1;
        ox[3] = 24; oy[3] = 10; odx[3] = 0; ody[3] = -1;
        ox[4] = 20; oy[4] = 12; odx[4] = 0; ody[4] = 1;
        ox[5] = 45; oy[5] = 14; odx[5] = 0; ody[5] = -1;
        ox[6] = 36; oy[6] = 17; odx[6] = 0; ody[6] = 1;
    } else if (nivel == 4) {
        // Barrido HORIZONTAL entre los desvios del nivel 4
        cantObs = 8; velMs = 130;
        ox[0] = 8;  oy[0] = 5;  odx[0] = 1;  ody[0] = 0;
        ox[1] = 8;  oy[1] = 12; odx[1] = -1; ody[1] = 0;
        ox[2] = 21; oy[2] = 7;  odx[2] = 1;  ody[2] = 0;
        ox[3] = 21; oy[3] = 15; odx[3] = -1; ody[3] = 0;
        ox[4] = 35; oy[4] = 11; odx[4] = 1;  ody[4] = 0;
        ox[5] = 49; oy[5] = 6;  odx[5] = -1; ody[5] = 0;
        ox[6] = 49; oy[6] = 10; odx[6] = 1;  ody[6] = 0;
        ox[7] = 62; oy[7] = 12; odx[7] = -1; ody[7] = 0;
    } else if (nivel == 5) {
        // Barrido VERTICAL en los 5 carriles horizontales
        cantObs = 10; velMs = 120;
        ox[0] = 20; oy[0] = 3;  odx[0] = 0; ody[0] = 1;
        ox[1] = 44; oy[1] = 4;  odx[1] = 0; ody[1] = -1;
        ox[2] = 54; oy[2] = 7;  odx[2] = 0; ody[2] = 1;
        ox[3] = 30; oy[3] = 8;  odx[3] = 0; ody[3] = -1;
        ox[4] = 18; oy[4] = 11; odx[4] = 0; ody[4] = 1;
        ox[5] = 42; oy[5] = 10; odx[5] = 0; ody[5] = -1;
        ox[6] = 60; oy[6] = 12; odx[6] = 0; ody[6] = 1;
        ox[7] = 38; oy[7] = 14; odx[7] = 0; ody[7] = 1;
        ox[8] = 34; oy[8] = 17; odx[8] = 0; ody[8] = 1;
        ox[9] = 52; oy[9] = 18; odx[9] = 0; ody[9] = -1;
    } else if (nivel == 6) {
        // Doble barrido HORIZONTAL por camara + puerta
        cantObs = 11; velMs = 110;
        ox[0]  = 6;  oy[0]  = 6;  odx[0]  = 1;  ody[0]  = 0;
        ox[1]  = 9;  oy[1]  = 12; odx[1]  = -1; ody[1]  = 0;
        ox[2]  = 18; oy[2]  = 8;  odx[2]  = 1;  ody[2]  = 0;
        ox[3]  = 15; oy[3]  = 14; odx[3]  = -1; ody[3]  = 0;
        ox[4]  = 30; oy[4]  = 6;  odx[4]  = -1; ody[4]  = 0;
        ox[5]  = 27; oy[5]  = 13; odx[5]  = 1;  ody[5]  = 0;
        ox[6]  = 42; oy[6]  = 9;  odx[6]  = 1;  ody[6]  = 0;
        ox[7]  = 45; oy[7]  = 15; odx[7]  = -1; ody[7]  = 0;
        ox[8]  = 54; oy[8]  = 7;  odx[8]  = -1; ody[8]  = 0;
        ox[9]  = 52; oy[9]  = 13; odx[9]  = 1;  ody[9]  = 0;
        ox[10] = 65; oy[10] = 11; odx[10] = 1;  ody[10] = 0;
    } else if (nivel == 7) {
        // Barrido VERTICAL rapido + 2 puertas
        cantObs = 11; velMs = 100;
        ox[0]  = 18; oy[0]  = 2;  odx[0]  = 0; ody[0]  = 1;
        ox[1]  = 36; oy[1]  = 4;  odx[1]  = 0; ody[1]  = -1;
        ox[2]  = 54; oy[2]  = 3;  odx[2]  = 0; ody[2]  = 1;
        ox[3]  = 50; oy[3]  = 6;  odx[3]  = 0; ody[3]  = 1;
        ox[4]  = 28; oy[4]  = 8;  odx[4]  = 0; ody[4]  = -1;
        ox[5]  = 16; oy[5]  = 10; odx[5]  = 0; ody[5]  = 1;
        ox[6]  = 38; oy[6]  = 12; odx[6]  = 0; ody[6]  = -1;
        ox[7]  = 58; oy[7]  = 11; odx[7]  = 0; ody[7]  = 1;
        ox[8]  = 44; oy[8]  = 14; odx[8]  = 0; ody[8]  = 1;
        ox[9]  = 22; oy[9]  = 15; odx[9]  = 0; ody[9]  = -1;
        ox[10] = 40; oy[10] = 17; odx[10] = 0; ody[10] = 1;
    } else if (nivel == 8) {
        // 7 camaras estrechas + barrido HORIZONTAL rapido
        cantObs = 12; velMs = 90;
        ox[0]  = 5;  oy[0]  = 6;  odx[0]  = 1;  ody[0]  = 0;
        ox[1]  = 6;  oy[1]  = 12; odx[1]  = -1; ody[1]  = 0;
        ox[2]  = 15; oy[2]  = 8;  odx[2]  = 1;  ody[2]  = 0;
        ox[3]  = 14; oy[3]  = 14; odx[3]  = -1; ody[3]  = 0;
        ox[4]  = 25; oy[4]  = 6;  odx[4]  = 1;  ody[4]  = 0;
        ox[5]  = 24; oy[5]  = 12; odx[5]  = -1; ody[5]  = 0;
        ox[6]  = 35; oy[6]  = 9;  odx[6]  = 1;  ody[6]  = 0;
        ox[7]  = 34; oy[7]  = 15; odx[7]  = -1; ody[7]  = 0;
        ox[8]  = 45; oy[8]  = 7;  odx[8]  = 1;  ody[8]  = 0;
        ox[9]  = 44; oy[9]  = 13; odx[9]  = -1; ody[9]  = 0;
        ox[10] = 55; oy[10] = 10; odx[10] = 1;  ody[10] = 0;
        ox[11] = 65; oy[11] = 12; odx[11] = -1; ody[11] = 0;
    } else if (nivel == 9) {
        // 14 enemigos VERTICALES a 80ms + 2 puertas
        cantObs = 14; velMs = 80;
        ox[0]  = 16; oy[0]  = 2;  odx[0]  = 0; ody[0]  = 1;
        ox[1]  = 32; oy[1]  = 4;  odx[1]  = 0; ody[1]  = -1;
        ox[2]  = 48; oy[2]  = 3;  odx[2]  = 0; ody[2]  = 1;
        ox[3]  = 56; oy[3]  = 6;  odx[3]  = 0; ody[3]  = 1;
        ox[4]  = 40; oy[4]  = 8;  odx[4]  = 0; ody[4]  = -1;
        ox[5]  = 24; oy[5]  = 7;  odx[5]  = 0; ody[5]  = 1;
        ox[6]  = 14; oy[6]  = 10; odx[6]  = 0; ody[6]  = 1;
        ox[7]  = 30; oy[7]  = 12; odx[7]  = 0; ody[7]  = -1;
        ox[8]  = 46; oy[8]  = 11; odx[8]  = 0; ody[8]  = 1;
        ox[9]  = 60; oy[9]  = 12; odx[9]  = 0; ody[9]  = -1;
        ox[10] = 48; oy[10] = 14; odx[10] = 0; ody[10] = 1;
        ox[11] = 26; oy[11] = 15; odx[11] = 0; ody[11] = -1;
        ox[12] = 36; oy[12] = 17; odx[12] = 0; ody[12] = 1;
        ox[13] = 54; oy[13] = 18; odx[13] = 0; ody[13] = -1;
    } else if (nivel == 10) {
        // FINAL BOSS: 15 enemigos HORIZONTALES a 65ms en 8 camaras + 3 puertas + 60s
        cantObs = 15; velMs = 65;
        ox[0]  = 5;  oy[0]  = 6;  odx[0]  = 1;  ody[0]  = 0;
        ox[1]  = 5;  oy[1]  = 12; odx[1]  = -1; ody[1]  = 0;
        ox[2]  = 13; oy[2]  = 8;  odx[2]  = 1;  ody[2]  = 0;
        ox[3]  = 14; oy[3]  = 14; odx[3]  = -1; ody[3]  = 0;
        ox[4]  = 22; oy[4]  = 6;  odx[4]  = 1;  ody[4]  = 0;
        ox[5]  = 23; oy[5]  = 12; odx[5]  = -1; ody[5]  = 0;
        ox[6]  = 31; oy[6]  = 8;  odx[6]  = 1;  ody[6]  = 0;
        ox[7]  = 32; oy[7]  = 14; odx[7]  = -1; ody[7]  = 0;
        ox[8]  = 40; oy[8]  = 6;  odx[8]  = 1;  ody[8]  = 0;
        ox[9]  = 41; oy[9]  = 12; odx[9]  = -1; ody[9]  = 0;
        ox[10] = 49; oy[10] = 8;  odx[10] = 1;  ody[10] = 0;
        ox[11] = 50; oy[11] = 14; odx[11] = -1; ody[11] = 0;
        ox[12] = 58; oy[12] = 7;  odx[12] = 1;  ody[12] = 0;
        ox[13] = 59; oy[13] = 13; odx[13] = -1; ody[13] = 0;
        ox[14] = 66; oy[14] = 11; odx[14] = 1;  ody[14] = 0;
    }
}

// Que hace: Mueve obstaculos borrando limpio (" "), rebotando contra paredes/puertas.
// Recibe: Coordenadas del mapa, nivel, puerta, congelados, arreglos y cantidad.
// Retorna: Nada (void).
void moverObstaculos(int mapX, int mapY, int nivel, bool puertaCerrada, bool congelados,
                     int ox[], int oy[], int odx[], int ody[], int cantObs) {
    for (int i = 0; i < cantObs; i++) {
        if (!congelados) {
            gotoxy(mapX + ox[i], mapY + oy[i]);
            cout << " ";

            int nx = ox[i] + odx[i];
            int ny = oy[i] + ody[i];

            bool chocaPared = esParedNivel(nx, ny, nivel) ||
                              (puertaCerrada && esPuertaNivel(nx, ny, nivel));
            if (chocaPared) {
                odx[i] = -odx[i];
                ody[i] = -ody[i];
                nx = ox[i] + odx[i];
                ny = oy[i] + ody[i];
                if (!esParedNivel(nx, ny, nivel) && !(puertaCerrada && esPuertaNivel(nx, ny, nivel))) {
                    ox[i] = nx;
                    oy[i] = ny;
                }
            } else {
                ox[i] = nx;
                oy[i] = ny;
            }
        }

        color(congelados ? COL_CELESTE : COL_ROJO);
        gotoxy(mapX + ox[i], mapY + oy[i]);
        cout << "X";
        color(COL_NORMAL);
    }
}

// Que hace: Dibuja el simbolo del Power-Up activo en el laberinto.
// Recibe: Coordenadas del mapa, posicion (pux, puy) y tipoPU (1=S, 2=C, 3=+).
// Retorna: Nada (void).
void dibujarPowerUp(int mapX, int mapY, int pux, int puy, int tipoPU) {
    if (tipoPU <= 0) return;
    gotoxy(mapX + pux, mapY + puy);
    if (tipoPU == 1) { color(COL_CELESTE); cout << "S"; }
    else if (tipoPU == 2) { color(COL_AZUL); cout << "C"; }
    else { color(COL_VERDE); cout << "+"; }
    color(COL_NORMAL);
}

// Que hace: Ubica un Power-Up estrategico antes de los tramos dificiles de cada nivel.
// Recibe: Coordenadas del mapa, nivel, vidas actuales y referencias pux, puy, tipoPU.
// Retorna: Nada (void).
void generarPowerUpNivel(int mapX, int mapY, int nivel, int vidas,
                         int &pux, int &puy, int &tipoPU) {
    if (nivel < 2) {
        tipoPU = 0;
        return;
    }

    // Posiciones estrategicas en giros seguros antes de tramos complicados
    switch (nivel) {
        case 2:  pux = 32; puy = 3;  break;
        case 3:  pux = 67; puy = 8;  break;
        case 4:  pux = 30; puy = 3;  break;
        case 5:  pux = 4;  puy = 11; break;
        case 6:  pux = 38; puy = 17; break;
        case 7:  pux = 67; puy = 7;  break;
        case 8:  pux = 32; puy = 17; break;
        case 9:  pux = 4;  puy = 11; break;
        case 10: pux = 29; puy = 17; break;
    }

    // Si tiene 3 vidas, siempre genera Escudo (S) o Congelar (C) para que sea util
    if (vidas < 3) {
        tipoPU = 1 + rand() % 3;
    } else {
        tipoPU = 1 + rand() % 2;
    }

    dibujarPowerUp(mapX, mapY, pux, puy, tipoPU);
}

// Que hace: Ejecuta el bucle principal de un nivel con Power-Ups, corazones y puntaje.
// Recibe: Numero de nivel, referencia a vidas restantes y referencia al puntaje.
// Retorna: true si se supero el nivel, false si perdio o presiono ESC.
bool jugarNivel(int nivel, int &vidas, int &puntaje) {
    system("cls");
    ocultarCursor();

    int mapX = getOffsetX(ANCHO_MAPA);
    int mapY = getOffsetY(ALTO_MAPA + 7);

    int px = 2, py = 2;
    int ox[MAX_OBS], oy[MAX_OBS], odx[MAX_OBS], ody[MAX_OBS];
    int cantObs = 0, velMs = 150;
    configurarObstaculos(nivel, ox, oy, odx, ody, cantObs, velMs);

    bool puertaCerrada = true;
    bool puertaAnterior = true;
    dibujarNivel(mapX, mapY, nivel, puertaCerrada);

    int pux = 0, puy = 0, tipoPU = 0;
    generarPowerUpNivel(mapX, mapY, nivel, vidas, pux, puy, tipoPU);

    time_t finEscudo = 0;
    time_t finCongelar = 0;

    color(COL_VERDE);
    gotoxy(mapX + px, mapY + py); cout << "A";
    color(COL_NORMAL);

    int dashY = mapY + ALTO_MAPA + 2;
    for (int v = 0; v < 3; v++) {
        dibujarCorazonGrande(mapX + 2 + v * 9, dashY, v < vidas);
    }
    dibujarPuntajeGrande(puntaje, mapX + ANCHO_MAPA - 24, dashY, COL_AMARILLO);

    time_t inicio = time(0);
    int ticks = 0;
    int ticksPorPaso = velMs / 30;
    if (ticksPorPaso < 1) ticksPorPaso = 1;

    while (vidas > 0) {
        time_t ahora = time(0);
        int seg = static_cast<int>(ahora - inicio);
        bool escudoActivo = (ahora < finEscudo);
        bool congelarActivo = (ahora < finCongelar);

        if (nivel == 10 && seg >= 60) {
            vidas = 0;
            return false;
        }

        // HUD superior con estado de Power-Ups
        gotoxy(mapX + 2, mapY);
        color(COL_CELESTE); cout << "[ NV " << setw(2) << nivel << "/10 ] ";
        if (escudoActivo) {
            color(COL_AMARILLO); cout << "ESCUDO:" << (finEscudo - ahora) << "s ";
        } else if (congelarActivo) {
            color(COL_CELESTE);  cout << "HIELO:" << (finCongelar - ahora) << "s  ";
        } else {
            color(COL_GRIS);     cout << "S/C/+:PU   ";
        }
        color(COL_BLANCO);
        if (nivel == 10) {
            color(60 - seg <= 10 ? COL_ROJO : COL_AMARILLO);
            cout << "RESTA:" << setw(2) << (60 - seg) << "s   ";
        } else {
            cout << "TIEMPO:" << setw(2) << seg << "s   ";
        }
        color(COL_GRIS); cout << "[ESC] Menu";
        color(COL_NORMAL);

        // Puertas alternan cada 3 segundos
        puertaCerrada = ((seg / 3) % 2 == 0);
        if (puertaCerrada != puertaAnterior) {
            puertaAnterior = puertaCerrada;
            for (int y = 1; y <= ALTO_MAPA; y++) {
                for (int x = 1; x <= ANCHO_MAPA; x++) {
                    if (esPuertaNivel(x, y, nivel)) {
                        gotoxy(mapX + x, mapY + y);
                        if (puertaCerrada) {
                            color(COL_AMARILLO); cout << "="; color(COL_NORMAL);
                        } else {
                            cout << " ";
                        }
                    }
                }
            }
        }

        // 1. Leer teclado sin bloquear
        int nx = px, ny = py;
        if (kbhit()) {
            int tecla = getch();
            if (tecla == 0 || tecla == 224) {
                tecla = getch();
                if (tecla == 72) ny--;
                else if (tecla == 80) ny++;
                else if (tecla == 75) nx--;
                else if (tecla == 77) nx++;
            } else if (tecla == 27) {
                return false;
            } else {
                if (tecla == 'w' || tecla == 'W') ny--;
                else if (tecla == 's' || tecla == 'S') ny++;
                else if (tecla == 'a' || tecla == 'A') nx--;
                else if (tecla == 'd' || tecla == 'D') nx++;
            }
        }

        // 2. Mover jugador si no hay pared ni puerta cerrada
        if (nx != px || ny != py) {
            bool bloqueado = esParedNivel(nx, ny, nivel) ||
                             (puertaCerrada && esPuertaNivel(nx, ny, nivel));
            if (!bloqueado) {
                gotoxy(mapX + px, mapY + py); cout << " ";
                px = nx; py = ny;
                color(escudoActivo ? COL_AMARILLO : COL_VERDE);
                gotoxy(mapX + px, mapY + py); cout << "A";
                color(COL_NORMAL);
            }
        }

        // 3. Recoger Power-Up
        if (tipoPU > 0 && px == pux && py == puy) {
            if (tipoPU == 1) {
                finEscudo = ahora + 6;
            } else if (tipoPU == 2) {
                finCongelar = ahora + 5;
            } else if (tipoPU == 3) {
                if (vidas < 3) {
                    vidas++;
                    for (int v = 0; v < 3; v++) {
                        dibujarCorazonGrande(mapX + 2 + v * 9, dashY, v < vidas);
                    }
                } else {
                    puntaje += 150;
                    dibujarPuntajeGrande(puntaje, mapX + ANCHO_MAPA - 24, dashY, COL_AMARILLO);
                }
            }
            tipoPU = 0;
        }

        // 4. Mover obstaculos segun velocidad del nivel
        ticks++;
        if (ticks >= ticksPorPaso) {
            ticks = 0;
            moverObstaculos(mapX, mapY, nivel, puertaCerrada, congelarActivo,
                            ox, oy, odx, ody, cantObs);
            if (tipoPU > 0) dibujarPowerUp(mapX, mapY, pux, puy, tipoPU);
        }

        // 5. Revisar choques (ignora si tiene escudo activo)
        bool golpeado = false;
        if (!escudoActivo) {
            for (int i = 0; i < cantObs; i++) {
                if (px == ox[i] && py == oy[i]) golpeado = true;
            }
        }

        if (golpeado) {
            vidas--;
            for (int v = 0; v < 3; v++) {
                dibujarCorazonGrande(mapX + 2 + v * 9, dashY, v < vidas);
            }
            gotoxy(mapX + px, mapY + py); cout << " ";
            if (vidas <= 0) return false;
            px = 2; py = 2;
            color(COL_VERDE);
            gotoxy(mapX + px, mapY + py); cout << "A";
            color(COL_NORMAL);
            Sleep(200);
        }

        // 6. Revisar llegada a la meta
        if (px == ANCHO_MAPA - 1 && py == ALTO_MAPA - 1) {
            puntaje += nivel * 100;
            dibujarPuntajeGrande(puntaje, mapX + ANCHO_MAPA - 24, dashY, COL_VERDE);
            color(COL_VERDE);
            gotoxy(mapX + 18, mapY + ALTO_MAPA + 1);
            cout << "NIVEL " << nivel << " SUPERADO! (+" << nivel * 100 << " pts)";
            color(COL_NORMAL);
            Sleep(750);
            return true;
        }

        Sleep(30);
    }
    return false;
}

// Que hace: Coordina la progresion de los 10 niveles del modo Un Jugador.
// Recibe: Referencia al record de nivel de la sesion.
// Retorna: Nada (void).
void modoUnJugador(int &recordNivel) {
    int vidas = 3;
    int nivelActual = 1;
    int puntaje = 0;
    bool ganoTodo = true;

    while (nivelActual <= 10 && vidas > 0) {
        bool superado = jugarNivel(nivelActual, vidas, puntaje);
        if (superado) {
            if (nivelActual > recordNivel) recordNivel = nivelActual;
            nivelActual++;
        } else {
            ganoTodo = false;
            if (vidas > 0) return;
            break;
        }
    }

    if (ganoTodo) pantallaFinal(1, vidas, puntaje);
    else pantallaFinal(2, nivelActual, puntaje);
}

// ============================================================================
// MODO 2: DOS JUGADORES (DUELO CON MAPAS ALEATORIOS)
// ============================================================================

// Que hace: Genera bloques internos aleatorios y simetricos para cada partida de duelo.
// Recibe: Estilo de mapa (1 o 2), arreglos 1D de bloques (x, y, ancho, alto) y cantidad.
// Retorna: Nada (void).
void generarBloquesDuelo(int mapa, int bx[], int by[], int bw[], int bh[], int &cantBloques) {
    cantBloques = 0;
    int pares = (mapa == 1) ? 5 : 6;

    for (int i = 0; i < pares && cantBloques + 1 < MAX_BLOQUES_D; i++) {
        int w = 4 + rand() % 7;
        int h = (mapa == 1) ? (1 + rand() % 2) : (2 + rand() % 4);
        int x = 8 + rand() % 20;
        int y = 4 + rand() % (ALTO_MAPA - h - 5);

        bx[cantBloques] = x;
        by[cantBloques] = y;
        bw[cantBloques] = w;
        bh[cantBloques] = h;
        cantBloques++;

        bx[cantBloques] = ANCHO_MAPA - x - w + 1;
        by[cantBloques] = (mapa == 1) ? y : (ALTO_MAPA - y - h + 1);
        bw[cantBloques] = w;
        bh[cantBloques] = h;
        cantBloques++;
    }
}

// Que hace: Determina si (x, y) es borde o choca con alguno de los bloques aleatorios.
// Recibe: Coordenadas x, y y los arreglos de bloques del duelo.
// Retorna: true si hay pared, false si esta libre.
bool esParedDuelo(int x, int y, int bx[], int by[], int bw[], int bh[], int cantBloques) {
    if (x == 1 || x == ANCHO_MAPA || y == 1 || y == ALTO_MAPA) return true;

    if (x <= 6 && y <= 5) return false;
    if (x >= ANCHO_MAPA - 5 && y <= 5) return false;
    if (x >= 32 && x <= 38 && (y == 9 || y == 10 || y == 16 || y == 17)) return false;

    for (int i = 0; i < cantBloques; i++) {
        if (x >= bx[i] && x < bx[i] + bw[i] && y >= by[i] && y < by[i] + bh[i]) {
            return true;
        }
    }
    return false;
}

// Que hace: Dibuja el mapa aleatorio de duelo, la meta (M) y el boost (+).
// Recibe: Coordenadas base, arreglos de bloques, meta (mx, my), boost y estado.
// Retorna: Nada (void).
void dibujarMapaDuelo(int ox, int oy, int bx[], int by[], int bw[], int bh[], int cantBloques,
                      int mx, int my, int boostX, int boostY, bool boostDisp) {
    for (int y = 1; y <= ALTO_MAPA; y++) {
        for (int x = 1; x <= ANCHO_MAPA; x++) {
            if (x == 1 || x == ANCHO_MAPA || y == 1 || y == ALTO_MAPA) {
                color(COL_CELESTE);
                gotoxy(ox + x, oy + y);
                if ((x == 1 || x == ANCHO_MAPA) && (y == 1 || y == ALTO_MAPA)) cout << "+";
                else if (y == 1 || y == ALTO_MAPA) cout << "=";
                else cout << "|";
            } else if (esParedDuelo(x, y, bx, by, bw, bh, cantBloques)) {
                color(COL_GRIS);
                gotoxy(ox + x, oy + y); cout << "#";
            }
        }
    }
    color(COL_AMARILLO);
    gotoxy(ox + mx, oy + my); cout << "M";

    if (boostDisp) {
        color(COL_MORADO);
        gotoxy(ox + boostX, oy + boostY); cout << "+";
    }
    color(COL_NORMAL);
}

// Que hace: Verifica si el efecto del boost (10 segundos) sigue activo.
// Recibe: Marca de tiempo time_t cuando se tomo el boost.
// Retorna: true si han pasado menos de 10 segundos, false en caso contrario.
bool boostActivo(time_t inicio) {
    return (time(0) - inicio) < DURACION_BOOST;
}

// Que hace: Ejecuta una partida completa del modo Duelo con mapa aleatorio.
// Recibe: Estilo de mapa (1 o 2), referencia a motivo, y victorias de J1 y J2.
// Retorna: 1 si gana J1, 2 si gana J2, 0 si se presiono ESC.
int jugarDuelo(int mapa, int &motivo, int vicJ1, int vicJ2) {
    system("cls");
    ocultarCursor();

    int mapX = getOffsetX(ANCHO_MAPA);
    int mapY = getOffsetY(ALTO_MAPA + 7);

    int bx[MAX_BLOQUES_D], by[MAX_BLOQUES_D], bw[MAX_BLOQUES_D], bh[MAX_BLOQUES_D];
    int cantBloques = 0;
    generarBloquesDuelo(mapa, bx, by, bw, bh, cantBloques);

    int x1 = 3, y1 = 3;
    int x2 = ANCHO_MAPA - 2, y2 = 3;
    int mx = 35, my = (mapa == 1) ? 17 : 10;
    int boostX = 35, boostY = (mapa == 1) ? 9 : 16;

    bool boostDisp = true;
    bool j1Boost = false, j2Boost = false;
    time_t inicioB1 = 0, inicioB2 = 0;

    dibujarMapaDuelo(mapX, mapY, bx, by, bw, bh, cantBloques, mx, my, boostX, boostY, boostDisp);

    color(COL_VERDE);
    gotoxy(mapX + x1, mapY + y1); cout << "1";
    color(COL_CELESTE);
    gotoxy(mapX + x2, mapY + y2); cout << "2";

    int dashY = mapY + ALTO_MAPA + 2;
    color(COL_VERDE);    gotoxy(mapX + 16, dashY + 1); cout << "J1:";
    dibujarDigitoGrande(vicJ1 % 10, mapX + 21, dashY, COL_VERDE);
    color(COL_AMARILLO); gotoxy(mapX + 34, dashY + 1); cout << "VS";
    color(COL_CELESTE);  gotoxy(mapX + 43, dashY + 1); cout << "J2:";
    dibujarDigitoGrande(vicJ2 % 10, mapX + 48, dashY, COL_CELESTE);
    color(COL_NORMAL);

    while (true) {
        if (j1Boost && !boostActivo(inicioB1)) {
            j1Boost = false;
            color(COL_VERDE);
            gotoxy(mapX + x1, mapY + y1); cout << "1";
            color(COL_NORMAL);
        }
        if (j2Boost && !boostActivo(inicioB2)) {
            j2Boost = false;
            color(COL_CELESTE);
            gotoxy(mapX + x2, mapY + y2); cout << "2";
            color(COL_NORMAL);
        }

        gotoxy(mapX + 2, mapY);
        color(COL_CELESTE);
        cout << "[ DUELO " << (mapa == 1 ? "'COLISEO'" : "'BIFURCACION'") << " ]   ";
        if (j1Boost) {
            color(COL_ROJO);
            cout << "J1 BOOST: " << setw(2) << (DURACION_BOOST - (time(0) - inicioB1)) << "s (ELIMINA!)   ";
        } else if (j2Boost) {
            color(COL_ROJO);
            cout << "J2 BOOST: " << setw(2) << (DURACION_BOOST - (time(0) - inicioB2)) << "s (ELIMINA!)   ";
        } else {
            color(COL_GRIS);
            cout << "J1(WASD) vs J2(Flechas)  [ESC]";
        }
        color(COL_NORMAL);

        int nx1 = x1, ny1 = y1;
        int nx2 = x2, ny2 = y2;

        while (kbhit()) {
            int tecla = getch();
            if (tecla == 0 || tecla == 224) {
                tecla = getch();
                if (tecla == 72) ny2--;
                else if (tecla == 80) ny2++;
                else if (tecla == 75) nx2--;
                else if (tecla == 77) nx2++;
            } else if (tecla == 27) {
                return 0;
            } else {
                if (tecla == 'w' || tecla == 'W') ny1--;
                else if (tecla == 's' || tecla == 'S') ny1++;
                else if (tecla == 'a' || tecla == 'A') nx1--;
                else if (tecla == 'd' || tecla == 'D') nx1++;
            }
        }

        if (nx1 != x1 || ny1 != y1) {
            if (esParedDuelo(nx1, ny1, bx, by, bw, bh, cantBloques)) { motivo = 2; return 2; }
            if (nx1 == x2 && ny1 == y2) {
                if (j1Boost) { motivo = 3; return 1; }
                if (j2Boost) { motivo = 3; return 2; }
                nx1 = x1; ny1 = y1;
            } else {
                gotoxy(mapX + x1, mapY + y1); cout << " ";
                x1 = nx1; y1 = ny1;
                if (boostDisp && x1 == boostX && y1 == boostY) {
                    boostDisp = false; j1Boost = true; inicioB1 = time(0);
                }
                color(j1Boost ? COL_ROJO : COL_VERDE);
                gotoxy(mapX + x1, mapY + y1); cout << "1";
                color(COL_NORMAL);
                if (x1 == mx && y1 == my) { motivo = 1; return 1; }
            }
        }

        if (nx2 != x2 || ny2 != y2) {
            if (esParedDuelo(nx2, ny2, bx, by, bw, bh, cantBloques)) { motivo = 2; return 1; }
            if (nx2 == x1 && ny2 == y1) {
                if (j2Boost) { motivo = 3; return 2; }
                if (j1Boost) { motivo = 3; return 1; }
                nx2 = x2; ny2 = y2;
            } else {
                gotoxy(mapX + x2, mapY + y2); cout << " ";
                x2 = nx2; y2 = ny2;
                if (boostDisp && x2 == boostX && y2 == boostY) {
                    boostDisp = false; j2Boost = true; inicioB2 = time(0);
                }
                color(j2Boost ? COL_ROJO : COL_CELESTE);
                gotoxy(mapX + x2, mapY + y2); cout << "2";
                color(COL_NORMAL);
                if (x2 == mx && y2 == my) { motivo = 1; return 2; }
            }
        }

        Sleep(25);
    }
}

// Que hace: Permite elegir mapa de duelo, ejecuta la partida y actualiza victorias.
// Recibe: Referencias a los contadores de victorias de J1 y J2.
// Retorna: Nada (void).
void modoDuelo(int &vicJ1, int &vicJ2) {
    int mapa = elegirMapaDuelo();
    if (mapa == 0) return;

    int motivo = 0;
    int ganador = jugarDuelo(mapa, motivo, vicJ1, vicJ2);

    if (ganador == 1) {
        vicJ1++;
        pantallaFinal(3, 1, motivo);
    } else if (ganador == 2) {
        vicJ2++;
        pantallaFinal(3, 2, motivo);
    }
}

// ============================================================================
// MODO 3: THE SNAKE (3 NIVELES - TABLERO COMPACTO 44x15 + BARRA GIGANTE)
// ============================================================================

// Que hace: Indica si (x, y) es un obstaculo fijo en el nivel de Snake.
// Recibe: Coordenadas internas x, y y numero de nivel (1 a 3).
// Retorna: true si hay obstaculo, false si esta libre.
bool esObstaculoSnake(int x, int y, int nivel) {
    if (nivel == 2) {
        if (y == 4 && x >= 8 && x <= 12) return true;
        if (y == 4 && x >= 32 && x <= 36) return true;
        if (y == 12 && x >= 8 && x <= 12) return true;
        if (y == 12 && x >= 32 && x <= 36) return true;
    } else if (nivel == 3) {
        if (y == 4 && x >= 7 && x <= 10) return true;
        if (y == 4 && x >= 34 && x <= 37) return true;
        if (y == 12 && x >= 7 && x <= 10) return true;
        if (y == 12 && x >= 34 && x <= 37) return true;
        if (x == 14 && y >= 7 && y <= 9) return true;
        if (x == 30 && y >= 7 && y <= 9) return true;
        if (y == 5 && x >= 20 && x <= 24) return true;
        if (y == 11 && x >= 20 && x <= 24) return true;
    }
    return false;
}

// Que hace: Dibuja el borde estilizado y los obstaculos del nivel actual de Snake.
// Recibe: Coordenadas base (ox, oy) y numero de nivel (1 a 3).
// Retorna: Nada (void).
void dibujarTableroSnake(int ox, int oy, int nivel) {
    for (int y = 1; y <= ALTO_SNAKE; y++) {
        for (int x = 1; x <= ANCHO_SNAKE; x++) {
            if (x == 1 || x == ANCHO_SNAKE || y == 1 || y == ALTO_SNAKE) {
                color(COL_CELESTE);
                gotoxy(ox + x, oy + y);
                if ((x == 1 || x == ANCHO_SNAKE) && (y == 1 || y == ALTO_SNAKE)) cout << "+";
                else if (y == 1 || y == ALTO_SNAKE) cout << "=";
                else cout << "|";
            } else if (esObstaculoSnake(x, y, nivel)) {
                color(COL_AMARILLO);
                gotoxy(ox + x, oy + y); cout << "#";
            }
        }
    }
    color(COL_NORMAL);
}

// Que hace: Revisa si la cabeza de la serpiente choco con su propio cuerpo.
// Recibe: Arreglos cx[], cy[] del cuerpo y el largo actual.
// Retorna: true si hay colision consigo misma, false en caso contrario.
bool chocaConsigo(int cx[], int cy[], int largo) {
    for (int i = 1; i < largo; i++) {
        if (cx[0] == cx[i] && cy[0] == cy[i]) return true;
    }
    return false;
}

// Que hace: Genera una fruta en una posicion aleatoria libre de serpiente y obstaculos.
// Recibe: Coordenadas base (ox, oy), arreglos de serpiente, largo, nivel y referencias fx, fy.
// Retorna: Nada (void).
void generarFruta(int ox, int oy, int cx[], int cy[], int largo, int nivel, int &fx, int &fy) {
    bool libre = false;
    while (!libre) {
        fx = 2 + rand() % (ANCHO_SNAKE - 2);
        fy = 2 + rand() % (ALTO_SNAKE - 2);
        libre = !esObstaculoSnake(fx, fy, nivel);
        for (int i = 0; i < largo && libre; i++) {
            if (cx[i] == fx && cy[i] == fy) libre = false;
        }
    }
    color(COL_ROJO);
    gotoxy(ox + fx, oy + fy); cout << "*";
    color(COL_NORMAL);
}

// Que hace: Ejecuta los 3 niveles del modo Snake centrados con barra y puntaje gigante.
// Recibe: Referencia al record de puntos de Snake de la sesion.
// Retorna: Nada (void).
void modoSnake(int &recordPuntos) {
    int puntos = 0;
    int nivel = 1;
    bool vivo = true;

    while (nivel <= 3 && vivo) {
        system("cls");
        ocultarCursor();

        int mapX = getOffsetX(ANCHO_SNAKE);
        int mapY = getOffsetY(ALTO_SNAKE + 7);
        int dashX = getOffsetX(62);
        int dashY = mapY + ALTO_SNAKE + 2;

        dibujarTableroSnake(mapX, mapY, nivel);

        int velMs = (nivel == 1) ? 130 : (nivel == 2 ? 95 : 65);
        int ptsFruta = nivel * 10;
        int frutasComidas = 0;

        int cx[MAX_SNAKE], cy[MAX_SNAKE];
        int largo = 4;
        int dx = 1, dy = 0;

        for (int i = 0; i < largo; i++) {
            cx[i] = 22 - i;
            cy[i] = 8;
        }

        int fx = 0, fy = 0;
        generarFruta(mapX, mapY, cx, cy, largo, nivel, fx, fy);
        dibujarBarraFrutasGrande(dashX, dashY, frutasComidas);
        dibujarPuntajeGrande(puntos, dashX + 38, dashY, COL_VERDE);

        while (vivo && frutasComidas < 10) {
            gotoxy(mapX + 1, mapY);
            color(COL_CELESTE); cout << "[ SNAKE NV " << nivel << "/3 ]  ";
            color(COL_BLANCO);  cout << "VEL: " << velMs << "ms  ";
            color(COL_GRIS);    cout << "[ESC] Menu";
            color(COL_NORMAL);

            if (kbhit()) {
                int tecla = getch();
                if (tecla == 0 || tecla == 224) {
                    tecla = getch();
                    if (tecla == 72 && dy != 1) { dx = 0; dy = -1; }
                    else if (tecla == 80 && dy != -1) { dx = 0; dy = 1; }
                    else if (tecla == 75 && dx != 1) { dx = -1; dy = 0; }
                    else if (tecla == 77 && dx != -1) { dx = 1; dy = 0; }
                } else if (tecla == 27) {
                    if (puntos > recordPuntos) recordPuntos = puntos;
                    return;
                } else {
                    if ((tecla == 'w' || tecla == 'W') && dy != 1) { dx = 0; dy = -1; }
                    else if ((tecla == 's' || tecla == 'S') && dy != -1) { dx = 0; dy = 1; }
                    else if ((tecla == 'a' || tecla == 'A') && dx != 1) { dx = -1; dy = 0; }
                    else if ((tecla == 'd' || tecla == 'D') && dx != -1) { dx = 1; dy = 0; }
                }
            }

            int colaX = cx[largo - 1];
            int colaY = cy[largo - 1];
            gotoxy(mapX + colaX, mapY + colaY); cout << " ";

            for (int i = largo - 1; i > 0; i--) {
                cx[i] = cx[i - 1];
                cy[i] = cy[i - 1];
            }
            cx[0] += dx;
            cy[0] += dy;

            if (cx[0] <= 1 || cx[0] >= ANCHO_SNAKE || cy[0] <= 1 || cy[0] >= ALTO_SNAKE ||
                esObstaculoSnake(cx[0], cy[0], nivel) || chocaConsigo(cx, cy, largo)) {
                vivo = false;
                break;
            }

            if (cx[0] == fx && cy[0] == fy) {
                if (largo < MAX_SNAKE) {
                    cx[largo] = colaX;
                    cy[largo] = colaY;
                    largo++;
                }
                frutasComidas++;
                puntos += ptsFruta;
                dibujarBarraFrutasGrande(dashX, dashY, frutasComidas);
                dibujarPuntajeGrande(puntos, dashX + 38, dashY, COL_AMARILLO);
                if (frutasComidas < 10) generarFruta(mapX, mapY, cx, cy, largo, nivel, fx, fy);
            }

            color(COL_VERDE);
            gotoxy(mapX + cx[1], mapY + cy[1]); cout << "o";
            color(COL_CELESTE);
            gotoxy(mapX + cx[0], mapY + cy[0]); cout << "@";
            color(COL_NORMAL);

            Sleep(velMs);
        }

        if (vivo) {
            nivel++;
            if (nivel <= 3) {
                color(COL_VERDE);
                gotoxy(mapX + 4, mapY + ALTO_SNAKE + 1);
                cout << "NIVEL SUPERADO! Subiendo al nivel " << nivel << "...";
                color(COL_NORMAL);
                Sleep(850);
            }
        }
    }

    if (puntos > recordPuntos) recordPuntos = puntos;
    if (vivo) pantallaFinal(4, puntos, 3);
    else pantallaFinal(5, puntos, nivel);
}