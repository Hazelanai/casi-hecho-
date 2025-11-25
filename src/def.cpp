#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <ctime>
#include "header.h"
using namespace std;

// Variables globales
Carrera histCarr[MAX_CARRERAS];
int numCarr = 0;
int ultimaCarreraGuardada = 0;  

int avanceAleatorio() {
    return (rand() % 6) + 1;
}

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void ocultarCursor() {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    cci.dwSize = 25;
    cci.bVisible = FALSE;
    SetConsoleCursorInfo(hCon, &cci);
}

void registrarJugadores(Jugador jugadores[], int &numJugadores) {
    cout << "Cuantos jugadores desea registrar?" << endl;
    cin >> numJugadores;

    while (numJugadores < 2 || numJugadores > 5) {
        cout << "Error, solo se permiten entre 2 y 5 jugadores. Intente de nuevo" << endl;
        cin >> numJugadores;
    }

    for (int i = 0; i < numJugadores; i++) {
        cout << "Jugador " << (i + 1) << endl;

        bool nombreValido = false;
        while (!nombreValido) {
            cout << "Nombre:" << endl;
            cin >> jugadores[i].nombre;

            nombreValido = true;
            for (int j = 0; j < i; j++) {
                if (jugadores[j].nombre == jugadores[i].nombre) {
                    nombreValido = false;
                    cout << "Error, este nombre ya fue registrado exactamente igual. Intente con otro." << endl;
                    break;
                }
            }
        }

        for (char c : jugadores[i].nombre) {
            if (isalpha(c)) {
                jugadores[i].simbolo = c;
                break;
            }
        }

        jugadores[i].victorias = 0;
        jugadores[i].carrerasJugadas = 0;
    }

    cout << "Jugadores registrados correctamente" << endl;
}

void dibujarPista(Jugador jugadores[], int numJugadores, int posiciones[], int largoPista) {
    system("cls");

    for (int i = 0; i < numJugadores; i++) {
        for (int c = 0; c < largoPista; c++) {
            if (c == posiciones[i])
                cout << jugadores[i].simbolo;
            else
                cout << " ";
        }
        cout << " | " << jugadores[i].nombre << endl;
    }
}

void playRace(Jugador jugadores[], int numJugadores) {
    ocultarCursor();

    int largoPista = 60;

    CONSOLE_SCREEN_BUFFER_INFO infoConsola;
    HANDLE hConsola = GetStdHandle(STD_OUTPUT_HANDLE);

    if (GetConsoleScreenBufferInfo(hConsola, &infoConsola)) {
        int anchoConsola = infoConsola.srWindow.Right - infoConsola.srWindow.Left - 10;
        if (anchoConsola < 20) anchoConsola = 20;
        if (anchoConsola > 120) anchoConsola = 120;
        largoPista = anchoConsola;
    }

    int posiciones[MAX_JUGADORES] = {0};

    time_t tiempoActual = time(nullptr);
    string fechaHora = ctime(&tiempoActual);
    if (!fechaHora.empty() && fechaHora.back() == '\n') fechaHora.pop_back();

    if (numCarr < MAX_CARRERAS) {
        histCarr[numCarr].fechaHora = fechaHora;
        histCarr[numCarr].numJugadores = numJugadores;

        for (int i = 0; i < numJugadores; i++)
            histCarr[numCarr].participantes[i] = jugadores[i].nombre;
    }

    bool carreraTerminada = false;

    while (!carreraTerminada) {
        for (int i = 0; i < numJugadores; i++) {
            if (posiciones[i] < largoPista - 1) {
                posiciones[i] += avanceAleatorio();
                if (posiciones[i] >= largoPista - 1)
                    posiciones[i] = largoPista - 1;
            }
            if (posiciones[i] == largoPista - 1) {
                carreraTerminada = true;
            }
        }

        dibujarPista(jugadores, numJugadores, posiciones, largoPista);
        Sleep(80);
    }

    int distancias[MAX_JUGADORES];
    int indices[MAX_JUGADORES];

    for (int i = 0; i < numJugadores; i++) {
        distancias[i] = posiciones[i];
        indices[i] = i;
    }

    for (int i = 0; i < numJugadores - 1; i++) {
        for (int j = 0; j < numJugadores - i - 1; j++) {
            if (distancias[j] < distancias[j + 1]) {
                int tmpDist = distancias[j]; distancias[j] = distancias[j + 1]; distancias[j + 1] = tmpDist;
                int tmpIdx = indices[j]; indices[j] = indices[j + 1]; indices[j + 1] = tmpIdx;
            }
        }
    }

    int meta = largoPista - 1;

    int ganadores[MAX_JUGADORES];
    int cantidadGanadores = 0;

    for (int i = 0; i < numJugadores; i++) {
        if (posiciones[i] == meta) {
            ganadores[cantidadGanadores++] = i;
        }
    }

    if (cantidadGanadores == 1) {
        int idxGanador = ganadores[0];
        histCarr[numCarr].ganador = jugadores[idxGanador].nombre;
        jugadores[idxGanador].victorias++;
        cout << "Ganador: " << jugadores[idxGanador].nombre << endl;

    } else if (cantidadGanadores > 1) {
        histCarr[numCarr].ganador = "Empate";
        cout << "Ganador: EMPATE entre ";

        for (int i = 0; i < cantidadGanadores; i++) {
            int id = ganadores[i];
            cout << jugadores[id].nombre;
            if (i + 1 < cantidadGanadores) cout << ", ";
            jugadores[id].empates++;
        }
        cout << endl;

    } else {
        int idxGanador = indices[0];
        histCarr[numCarr].ganador = jugadores[idxGanador].nombre;
        jugadores[idxGanador].victorias++;
        cout << "Ganador: " << jugadores[idxGanador].nombre << endl;
    }

    // Actualizar estadísticas
    for (int i = 0; i < numJugadores; i++) {
        jugadores[i].carrerasJugadas++;
        jugadores[i].derrotas = jugadores[i].carrerasJugadas - jugadores[i].victorias - jugadores[i].empates;
    }

    // Guardar orden en historial
    if (numCarr < MAX_CARRERAS) {
        for (int p = 0; p < numJugadores; p++) {
            histCarr[numCarr].posiciones[p] = indices[p];
            histCarr[numCarr].puntajes[p] = (numJugadores - p) * 2;
        }
        numCarr++;
    }

    cout << "Presione ENTER para continuar..." << endl;
    cin.ignore();
    cin.get();
}

void mostrarResumenCarreras() {
    if (numCarr == 0) {
        cout << "No se ha jugado ninguna carrera" << endl;
        return;
    }

    for (int c = 0; c < numCarr; c++) {
        cout << "Carrera " << (c + 1) << " - " << histCarr[c].fechaHora << endl;
        cout << "Ganador: " << histCarr[c].ganador << endl;

        int n = histCarr[c].numJugadores;
        int ultimo = 1;
        int anterior = histCarr[c].puntajes[0];

        for (int p = 0; p < n; p++) {
            int id = histCarr[c].posiciones[p];
            int lugar;

            if (p > 0 && histCarr[c].puntajes[p] == anterior)
                lugar = ultimo;
            else {
                lugar = p + 1;
                ultimo = lugar;
            }

            anterior = histCarr[c].puntajes[p];
            cout << lugar << "#: " << histCarr[c].participantes[id] << endl;
        }

        cout << "------------------------" << endl;
    }
}


void mostrarEstadisticas(Jugador jugs[], int numJugs) {
    if (numJugs == 0) {
        cout << "No hay jugadores registrados" << endl;
        return;
    }

    cout << "====== Estadisticas de jugadores ======" << endl;

    for (int i = 0; i < numJugs; i++) {
        cout << "Jugador: " << jugs[i].nombre << endl;
        cout << "  Victorias: " << jugs[i].victorias << endl;
        cout << "  Empates: " << jugs[i].empates << endl;
        cout << "  Derrotas: " << jugs[i].derrotas << endl;
        cout << "  Carreras jugadas: " << jugs[i].carrerasJugadas << endl;
        cout << "--------------------------" << endl << endl;
    }
}

void mostrarOrdenLlegada() {
    if (numCarr == 0) {
        cout << "No se ha jugado ninguna carrera" << endl;
        return;
    }

    int c = numCarr - 1; 
    cout << "=====================================" << endl;
    cout << "Carrera " << (c + 1) << " - " << histCarr[c].fechaHora;
    cout << "Ganador: " << histCarr[c].ganador << endl;
    cout << "Orden de llegada por puntajes:" << endl;

    int n = histCarr[c].numJugadores;
    int ultimo = 1;
    int anterior = histCarr[c].puntajes[0];

    for (int p = 0; p < n; p++) {
        int id = histCarr[c].posiciones[p];
        int valor = histCarr[c].puntajes[p];

        int lugar;
        if (p > 0 && valor == anterior)
            lugar = ultimo;
        else {
            lugar = p + 1;
            ultimo = lugar;
        }

        anterior = valor;

        cout << lugar << "#: " << histCarr[c].participantes[id]
             << " | Puntaje: " << valor << endl;
    }

    cout << "=====================================" << endl;
}

void mostrarTop3(Jugador jugs[], int numJugs) {
    if (numJugs == 0) {
        cout << "No hay jugadores registrados" << endl;
        return;
    }

    Jugador copia[MAX_JUGADORES];
    for (int i = 0; i < numJugs; i++)
        copia[i] = jugs[i];

    for (int i = 0; i < numJugs - 1; i++) {
        for (int j = 0; j < numJugs - i - 1; j++) {
            if (copia[j].victorias < copia[j + 1].victorias) {
                Jugador tmp = copia[j];
                copia[j] = copia[j + 1];
                copia[j + 1] = tmp;
            }
        }
    }

    int top = (numJugs < 3 ? numJugs : 3);

    cout << "--- Top 3 jugadores ---" << endl;
    for (int i = 0; i < top; i++) {
        cout << (i + 1) << "# "
             << copia[i].nombre
             << " | Victorias: " << copia[i].victorias
             << " | Empates: " << copia[i].empates
             << " | Derrotas: " << copia[i].derrotas
             << " | Carreras jugadas: " << copia[i].carrerasJugadas
             << endl;
    }
    cout << "------------------------" << endl;
}

void guardarHistorialArchivo(Jugador jugadores[], int numJugadores) {
    if (ultimaCarreraGuardada >= numCarr) {
        cout << "No hay nuevas carreras para guardar" << endl;
        return;
    }

    ofstream archivo("ResultadosCarrera.txt", ios::app);
    if (!archivo) {
        cout << "Error para abrir el archivo" << endl;
        return;
    }

    for (int c = ultimaCarreraGuardada; c < numCarr; c++) {
        archivo << "=====================================" << endl;
        archivo << "Carrera " << (c + 1) << endl;
        archivo << "Fecha: " << histCarr[c].fechaHora << endl;
        archivo << "Ganador: " << histCarr[c].ganador << endl;

        int n = histCarr[c].numJugadores;
        int ultimo = 1;
        int anterior = histCarr[c].puntajes[0];

        for (int p = 0; p < n; p++) {
            int id = histCarr[c].posiciones[p];
            int valor = histCarr[c].puntajes[p]; 

            int lugar;
            if (p > 0 && valor == anterior)
                lugar = ultimo;
            else {
                lugar = p + 1;
                ultimo = lugar;
            }
            anterior = valor;

            archivo << lugar << "#: " << histCarr[c].participantes[id]
                    << " | Puntaje: " << valor << endl;
        }

        archivo << "=====================================" << endl;
    }

    archivo << "====== Estadisticas de jugadores ======" << endl;
    for (int i = 0; i < numJugadores; i++) {
        archivo << "Jugador: " << jugadores[i].nombre << endl;
        archivo << "  Simbolo: " << jugadores[i].simbolo << endl;
        archivo << "  Victorias: " << jugadores[i].victorias << endl;
        archivo << "  Empates: " << jugadores[i].empates << endl;
        archivo << "  Derrotas: " << jugadores[i].derrotas << endl;
        archivo << "  Carreras jugadas: " << jugadores[i].carrerasJugadas << endl;
        archivo << "--------------------------" << endl;
    }

    archivo.close();
    ultimaCarreraGuardada = numCarr; 
    cout << "Historial y estadisticas guardadas correctamente" << endl;
}

void cargarHistorial() {
    ifstream archivo("ResultadosCarrera.txt");
    if (!archivo) return;

    string linea;
    int contadorCarreras = 0;

    while (getline(archivo, linea)) {
        if (linea.find("Carrera ") != string::npos) {
            contadorCarreras++;
        }
    }

    numCarr = contadorCarreras;
    ultimaCarreraGuardada = numCarr;
}

void cerrarSesion(Jugador jugadores[], int &numJugadores) {
    numJugadores = 0;
    for (int i = 0; i < MAX_JUGADORES; i++) jugadores[i] = Jugador();

    numCarr = 0;
    ultimaCarreraGuardada = 0;
    for (int i = 0; i < MAX_CARRERAS; i++) histCarr[i] = Carrera();

    ofstream archivo("ResultadosCarrera.txt", ios::trunc);
    if (!archivo) {
        cout << "Error al reiniciar el archivo de resultados" << endl;
        return;
    }
    archivo.close();

    cout << "Sesion cerrada. Juego reiniciado desde cero." << endl;
}
