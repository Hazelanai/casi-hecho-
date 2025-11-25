#ifndef HEADER_H
#define HEADER_H

#include <string>
using namespace std;  

#define MAX_JUGADORES 5
#define MAX_CARRERAS 100

struct Jugador {
    string nombre;
    char simbolo;
    int victorias = 0;
    int empates = 0;
    int derrotas = 0;
    int carrerasJugadas = 0;
    int posicion = 0;
};

struct Carrera {
    string ganador;
    int numJugadores;
    string participantes[MAX_JUGADORES];
    int posiciones[MAX_JUGADORES];
    int puntajes[MAX_JUGADORES];
    string fechaHora;
};

// Variables globales
extern Carrera histCarr[MAX_CARRERAS];
extern int numCarr;
extern int ultimaCarreraGuardada;

// Funciones
void gotoxy(int x, int y);
void ocultarCursor();
int avanceAleatorio();
void registrarJugadores(Jugador jugadores[], int &numJugadores);
void playRace(Jugador jugadores[], int players);
void mostrarResumenCarreras();
void mostrarEstadisticas(Jugador jugadores[], int numJugadores);
void mostrarOrdenLlegada();
void mostrarTop3(Jugador jugadores[], int numJugadores);
void guardarHistorialArchivo(Jugador jugadores[], int numJugadores);
void cargarHistorial();
void cerrarSesion(Jugador jugadores[], int &numJugadores);

#endif
