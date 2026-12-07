#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <sstream>

using namespace std;


//zona de definicion de funciones (juegos)

// Funcion para descontar el dinero de una apuesta
bool descontarSaldo(int &saldo, int apuesta) {

    if(apuesta <= 0) {
        cout << "La apuesta debe ser mayor que cero." << endl;
        return false;
    }

    if(apuesta > saldo) {
        cout << "No tienes suficiente dinero." << endl;
        return false;
    }

    saldo -= apuesta;
    return true;
}


// Funcion recursiva para avanzar los caballos
int avanzarCarrera(vector<int> &posiciones, vector<int> &avanceMin,
                   vector<int> &avanceMax, vector<string> &caballos,
                   int meta, int ronda) {

    int ganador = -1;
    float tiempoGanador = 2.0;

    cout << "\nRonda " << ronda << endl;

    for(int i = 0; i < caballos.size(); i++) {

        int anterior = posiciones[i];

        int avance = rand() % (avanceMax[i] - avanceMin[i] + 1)
                     + avanceMin[i];

        posiciones[i] += avance;

        cout << caballos[i] << ": "
             << posiciones[i] << "/" << meta << endl;

        // Revisar si algun caballo llego a la meta
        if(posiciones[i] >= meta) {

            float tiempo = (float)(meta - anterior) / avance;

            if(ganador == -1 || tiempo < tiempoGanador) {
                ganador = i;
                tiempoGanador = tiempo;
            }
        }
    }

    // Si algun caballo llego, termina la carrera
    if(ganador != -1) {
        return ganador;
    }

    // Si nadie ha llegado, comienza otra ronda
    return avanzarCarrera(posiciones, avanceMin, avanceMax,
                          caballos, meta, ronda + 1);
}


// Juego de carrera de caballos
int jugarCarreraCaballos(int &saldo) {

    vector<string> caballos;
    vector<int> cuotas;
    vector<int> avanceMin;
    vector<int> avanceMax;

    string linea;

    // Leer los caballos desde el archivo
    ifstream archivo("Datos/caballos.txt");

    if(!archivo.is_open()) {
        cout << "No se pudo abrir el archivo de caballos." << endl;
        return 0;
    }

    while(getline(archivo, linea)) {

        stringstream datos(linea);

        string nombre;
        int cuota, minimo, maximo;

        getline(datos, nombre, ';');

        if(datos >> cuota) {

            datos.ignore(1000, ';');

            if(datos >> minimo) {

                datos.ignore(1000, ';');

                if(datos >> maximo) {

                    if(cuota > 0 && minimo > 0 && maximo >= minimo) {
                        caballos.push_back(nombre);
                        cuotas.push_back(cuota);
                        avanceMin.push_back(minimo);
                        avanceMax.push_back(maximo);
                    }
                }
            }
        }
    }

    archivo.close();

    if(caballos.size() == 0) {
        cout << "No hay caballos disponibles." << endl;
        return 0;
    }

    cout << "\n====== CARRERA DE CABALLOS ======" << endl;

    cout << "\nTu saldo actual: " << saldo << endl;

    cout << "\nCaballos disponibles:" << endl;

    for(int i = 0; i < caballos.size(); i++) {
        cout << i + 1 << ". " << caballos[i]
             << " - Cuota: x" << cuotas[i] << endl;
    }

    // Seleccionar caballo
    int eleccion;

    do {
        cout << "\nSelecciona un caballo: ";
        cin >> eleccion;

        if(eleccion < 1 || eleccion > caballos.size()) {
            cout << "Opcion no valida." << endl;
        }

    } while(eleccion < 1 || eleccion > caballos.size());


    // Registrar apuesta
    int apuesta;
    bool valido = false;

    do {
        cout << "Cuanto deseas apostar?: ";

        if(!(cin >> apuesta)) {
            cin.clear();
            cin.ignore(1000, '\n');
            apuesta = 0;
            cout << "Ingresa un numero valido." << endl;
        }
        else {
            valido = descontarSaldo(saldo, apuesta);
        }

    } while(!valido);


    // Preparar la carrera
    vector<int> posiciones(caballos.size(), 0);

    int meta = 40;

    cout << "\n¡Comienza la carrera!" << endl;

    int resultado = avanzarCarrera(posiciones, avanceMin, avanceMax,
                                   caballos, meta, 1);

    cout << "\n====== RESULTADO ======" << endl;

    cout << "El ganador es: " << caballos[resultado] << endl;

    // Revisar si el jugador gano
    if(resultado == eleccion - 1) {

        int premio = apuesta * cuotas[eleccion - 1];

        cout << "¡Felicidades! Ganaste " << premio << endl;

        return premio;
    }
    else {

        cout << "Tu caballo no gano la carrera." << endl;
        cout << "Perdiste la apuesta." << endl;

        return 0;
    }
}


//Funciones quedan listas para que se implementen los otros juegos

int jugarBlackjack(int &saldo) {

    cout << "\nBlackjack aun no esta implementado." << endl;

    return 0;
}


int jugarRuleta(int &saldo) {

    cout << "\nRuleta aun no esta implementada." << endl;

    return 0;
}


int jugarDados(int &saldo) {

    cout << "\nDados aun no esta implementado." << endl;

    return 0;
}


int jugarTragamonedas(int &saldo) {

    cout << "\nTragamonedas aun no esta implementado." << endl;

    return 0;
}


// Funcion principal

int main() {

    srand(time(0));

    int opcion;

    do {

        cout << "\n========== CASA DE APUESTAS ==========" << endl;
        cout << "1. Nueva partida" << endl;
        cout << "2. Continuar partida guardada" << endl;
        cout << "3. Consultar historial" << endl;
        cout << "4. Salir" << endl;
        cout << "Selecciona una opcion: ";

        if(!(cin >> opcion)) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = 0;
        }


        // Crear nueva partida
        if(opcion == 1) {

            vector<string> nombres;
            vector<int> saldos;
            vector<bool> estado;

            int cantidad;

            do {
                cout << "\nCantidad de jugadores (1-4): ";

                if(!(cin >> cantidad)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cantidad = 0;
                }

                if(cantidad < 1 || cantidad > 4) {
                    cout << "Cantidad no valida." << endl;
                }

            } while(cantidad < 1 || cantidad > 4);


            // Registrar los nombres de los jugadores
            char confirmar;

            do {

                nombres.clear();
                saldos.clear();
                estado.clear();

                cin.ignore(1000, '\n');

                for(int i = 0; i < cantidad; i++) {

                    string nombre;

                    cout << "Nombre del jugador " << i + 1 << ": ";
                    getline(cin, nombre);

                    nombres.push_back(nombre);
                    saldos.push_back(1000);
                    estado.push_back(true);
                }


                // Mostrar los jugadores registrados
                cout << "\n========== JUGADORES ==========" << endl;

                cout << left << setw(25) << "Nombre"
                     << right << setw(15) << "Saldo" << endl;

                for(int i = 0; i < cantidad; i++) {

                    cout << left << setw(25) << nombres[i]
                         << right << setw(15) << saldos[i] << endl;
                }

                cout << "\nLos datos son correctos? (s/n): ";
                cin >> confirmar;

            } while(confirmar != 's' && confirmar != 'S');


            // Comenzar partida
            bool partida = true;
            bool modoSolo = (cantidad == 1);

            int ronda = 1;

            while(partida) {

                cout << "\n==================================" << endl;
                cout << "             RONDA " << ronda << endl;
                cout << "==================================" << endl;


                // Turno de cada jugador
                for(int i = 0; i < cantidad; i++) {

                    if(estado[i]) {

                        if(saldos[i] <= 0) {
                            estado[i] = false;
                            cout << nombres[i]
                                 << " se ha quedado sin dinero." << endl;
                            continue;
                        }

                        int opcionJuego;
                        int premio = 0;

                        cout << "\nTurno de: " << nombres[i] << endl;
                        cout << "Saldo actual: " << saldos[i] << endl;

                        cout << "\n1. Blackjack" << endl;
                        cout << "2. Ruleta" << endl;
                        cout << "3. Carrera de caballos" << endl;
                        cout << "4. Dados" << endl;
                        cout << "5. Tragamonedas" << endl;
                        cout << "6. Salir de la partida" << endl;

                        cout << "Selecciona un juego: ";

                        if(!(cin >> opcionJuego)) {
                            cin.clear();
                            cin.ignore(1000, '\n');
                            opcionJuego = 0;
                        }


                        // Seleccionar el juego
                        switch(opcionJuego) {

                            case 1:
                                premio = jugarBlackjack(saldos[i]);
                                break;

                            case 2:
                                premio = jugarRuleta(saldos[i]);
                                break;

                            case 3:
                                premio = jugarCarreraCaballos(saldos[i]);
                                break;

                            case 4:
                                premio = jugarDados(saldos[i]);
                                break;

                            case 5:
                                premio = jugarTragamonedas(saldos[i]);
                                break;

                            case 6:
                                estado[i] = false;
                                cout << nombres[i]
                                     << " ha salido de la partida." << endl;
                                break;

                            default:
                                cout << "Opcion no valida." << endl;
                        }

                        // Agregar el premio al saldo
                        saldos[i] += premio;
                    }
                }


                // Mostrar los saldos al terminar la ronda
                cout << "\n========== ESTADO DE LA PARTIDA ==========" << endl;

                cout << left << setw(25) << "Jugador"
                     << right << setw(15) << "Saldo" << endl;

                for(int i = 0; i < cantidad; i++) {

                    cout << left << setw(25) << nombres[i]
                         << right << setw(15) << saldos[i] << endl;
                }


                // Revisar cuantos jugadores siguen activos
                int activos = 0;
                int ganador = -1;

                for(int i = 0; i < cantidad; i++) {

                    if(estado[i] && saldos[i] > 0) {
                        activos++;
                        ganador = i;
                    }
                    else if(estado[i] && saldos[i] <= 0) {
                        estado[i] = false;
                    }
                }


                // Revisar si ya termino la partida
                if(activos == 0) {

                    cout << "\nLa partida ha terminado." << endl;
                    cout << "No quedan jugadores activos." << endl;

                    partida = false;
                }
                else if(activos == 1 && !modoSolo) {

                    cout << "\n¡Tenemos un ganador!" << endl;
                    cout << "Ganador: " << nombres[ganador] << endl;
                    cout << "Saldo final: " << saldos[ganador] << endl;

                    partida = false;
                }

                ronda++;
            }
        }


        else if(opcion == 2) {
            cout << "\nLa opcion de continuar partida aun no esta implementada." << endl;
        }

        else if(opcion == 3) {
            cout << "\nLa consulta del historial aun no esta implementada." << endl;
        }

        else if(opcion != 4) {
            cout << "\nOpcion no valida." << endl;
        }

    } while(opcion != 4);


    cout << "\nGracias por jugar en Casa de Apuestas." << endl;

    return 0;
}
