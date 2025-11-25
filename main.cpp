#include <iostream>
#include <cstdlib>
#include <limits>
#include "header.h"
using namespace std;


int main() {
    int opcion;
    Jugador jugadores[MAX_JUGADORES];
    int numJugadores = 0;

    cargarHistorial();


    do {
        cout << "|--------------------- MENU  ----------------------|" << endl;
        cout << "| 1. Registrar jugadores                           |" << endl;
        cout << "| 2. Iniciar carrera                               |" << endl;
        cout << "| 3. Mostrar resumen de cada carrera               |" << endl;
        cout << "| 4. Mostrar estadisticas                          |" << endl;
        cout << "| 5. Mostrar orden de llegada de la ultima carrera |" << endl;
        cout << "| 6. Mostrar top 3 jugadores                       |" << endl;
        cout << "| 7. Guardar resultados en archivo                 |" << endl;
        cout << "| 8. Salir                                         |" << endl;
        cout << "| 9. Cerrar sesion                                 |" << endl;
        cout << "|--------------------------------------------------|" << endl;

        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error, use solo numeros" << endl;
            continue;
        }

        switch (opcion) {
            case 1:
                registrarJugadores(jugadores, numJugadores);
                break;

            case 2:
                if (numJugadores < 2) {
                    cout << "Error, deben registrarse 2 o mas jugadores para iniciar la carrera" << endl;
                } else {
                    cout << "Iniciando carrera..." << endl;
                    playRace(jugadores, numJugadores);
                }
                break;

            case 3:
                cout << "Mostrando resumen de cada carrera..." << endl;
                mostrarResumenCarreras();
                break;

            case 4:
                cout << "Mostrando estadisticas..." << endl;
                mostrarEstadisticas(jugadores, numJugadores);
                break;

            case 5:
                cout << "Mostrando orden de llegada de la ultima carrera..." << endl;
                if (numCarr > 0) {
                    mostrarOrdenLlegada(); 
                } else {
                    cout << "No se ha jugado ninguna carrera aun." << endl;
                }
                break;

            case 6:
                cout << "Mostrando TOP 3 jugadores..." << endl;
                mostrarTop3(jugadores, numJugadores);
                break;

            case 7:
                cout << "Guardando resultados en archivo..." << endl;
                guardarHistorialArchivo(jugadores, numJugadores);
                break;

            case 8:
                cout << "Saliendo del programa..." << endl;
                break;

            case 9:
                cout << "Cerrando sesion y reiniciando juego..." << endl;
                cerrarSesion(jugadores, numJugadores);
                break;

            default:
                cout << "Error. Opcion invalida" << endl;
        }

        if (opcion != 8) {
            cout << "Presione ENTER para continuar..." << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            system("cls");
        }

    } while (opcion != 8);

    return 0;
}