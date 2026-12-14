#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <thread>
#include <chrono>

using namespace std;

// Condiciones de victoria de la partida
const int META_CREDITOS = 3000;
const int MAX_RONDAS = 10;


//zona de definicion de funciones (juegos)

// Pausa la ejecucion durante la cantidad de milisegundos indicada
void pausar(int milisegundos) {
    this_thread::sleep_for(chrono::milliseconds(milisegundos));
}

// Lee un entero; si lo escrito no es un numero devuelve -1
int leerEntero() {

    int x;

    if(!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }

    return x;
}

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

// Borra el contenido anterior de 'Registros/historial.txt' y escribe el encabezado
void reiniciarHistorial() {

    ofstream archivo("Registros/historial.txt");

    if(!archivo.is_open()) {
        cout << "Error: no se pudo reiniciar 'Registros/historial.txt'. "
             << "Verifica que la carpeta 'Registros' exista." << endl;
        return;
    }

    archivo << "Ronda;Jugador;Juego;Apuesta;Resultado;Pago;SaldoFinal\n";
    archivo.close();
}

// Agrega una jugada al archivo 'Registros/historial.txt'
void registrarHistorial(int ronda, const string &jugador, const string &juego,
                        int apuesta, const string &resultado,
                        int pago, int saldoFinal) {

    ofstream archivo("Registros/historial.txt", ios::app);

    if(!archivo.is_open()) {
        cout << "Error: no se pudo escribir en 'Registros/historial.txt'." << endl;
        return;
    }

    stringstream linea;
    linea << ronda << ";"
          << jugador << ";"
          << juego << ";"
          << apuesta << ";"
          << resultado << ";"
          << pago << ";"
          << saldoFinal << "\n";

    archivo << linea.str();
    archivo.close();
}

// Lee y muestra en pantalla todas las apuestas guardadas en 'Registros/historial.txt'
void consultarHistorial() {

    ifstream archivo("Registros/historial.txt");

    if(!archivo.is_open()) {
        cout << "\nNo se pudo abrir 'Registros/historial.txt'." << endl;
        return;
    }

    string linea;

    // Saltar la linea de encabezado
    if(!getline(archivo, linea)) {
        cout << "\nEl historial esta vacio." << endl;
        archivo.close();
        return;
    }

    cout << "\n+================================================================================+" << endl;
    cout << "|                             HISTORIAL DE APUESTAS                              |" << endl;
    cout << "+================================================================================+" << endl;
    cout << left << setw(7) << "Ronda"
         << setw(16) << "Jugador"
         << setw(21) << "Juego"
         << right << setw(9) << "Apuesta"
         << "  " << left << setw(10) << "Resultado"
         << right << setw(8) << "Pago"
         << setw(11) << "Saldo" << endl;
    cout << "----------------------------------------------------------------------------------" << endl;

    int registros = 0;

    while(getline(archivo, linea)) {
        if(linea.empty()) continue;

        stringstream datos(linea);
        string rondaTxt, jugador, juego, apuestaTxt, resultado, pagoTxt, saldoTxt;

        getline(datos, rondaTxt, ';');
        getline(datos, jugador, ';');
        getline(datos, juego, ';');
        getline(datos, apuestaTxt, ';');
        getline(datos, resultado, ';');
        getline(datos, pagoTxt, ';');
        getline(datos, saldoTxt, ';');

        cout << left << setw(7) << rondaTxt
             << setw(16) << jugador
             << setw(21) << juego
             << right << setw(9) << apuestaTxt
             << "  " << left << setw(10) << resultado
             << right << setw(8) << pagoTxt
             << setw(11) << saldoTxt << endl;

        registros++;
    }

    archivo.close();

    if(registros == 0) {
        cout << "Aun no se han registrado apuestas en la partida actual." << endl;
    }
    cout << "----------------------------------------------------------------------------------" << endl;
}

// Guarda la ronda actual, el turno y los datos de cada jugador
// en 'Registros/partida.txt' usando unicamente fstream y sstream
bool guardarPartida(int ronda,
                    int turno,
                    const vector<string> &nombres,
                    const vector<string> &contrasenas,
                    const vector<int> &saldos,
                    const vector<bool> &estado) {

    ofstream archivo("Registros/partida.txt");

    if(!archivo.is_open()) {
        cout << "Error: no se pudo guardar en 'Registros/partida.txt'. "
             << "Verifica que la carpeta 'Registros' exista." << endl;
        return false;
    }

    stringstream buffer;

    buffer << "RONDA;" << ronda << "\n";
    buffer << "TURNO;" << turno << "\n";
    buffer << "JUGADORES;" << nombres.size() << "\n";

    for(size_t i = 0; i < nombres.size(); i++) {
        buffer << nombres[i] << ";"
               << contrasenas[i] << ";"
               << saldos[i] << ";"
               << (estado[i] ? "ACTIVO" : "INACTIVO") << "\n";
    }

    archivo << buffer.str();
    archivo.close();

    return true;
}

// Lee los datos de la partida guardada desde 'Registros/partida.txt'
// Devuelve true si la lectura fue exitosa
bool cargarPartida(int &ronda,
                   int &turno,
                   vector<string> &nombres,
                   vector<string> &contrasenas,
                   vector<int> &saldos,
                   vector<bool> &estado) {

    ifstream archivo("Registros/partida.txt");

    if(!archivo.is_open()) {
        return false;
    }

    nombres.clear();
    contrasenas.clear();
    saldos.clear();
    estado.clear();

    string linea, etiqueta, valorTexto;
    int cantidadEsperada = 0;

    // Leer ronda
    if(!getline(archivo, linea)) return false;
    stringstream ssRonda(linea);
    getline(ssRonda, etiqueta, ';');
    getline(ssRonda, valorTexto, ';');
    if(etiqueta != "RONDA" || !(stringstream(valorTexto) >> ronda)) return false;

    // Leer turno
    if(!getline(archivo, linea)) return false;
    stringstream ssTurno(linea);
    getline(ssTurno, etiqueta, ';');
    getline(ssTurno, valorTexto, ';');
    if(etiqueta != "TURNO" || !(stringstream(valorTexto) >> turno)) return false;

    // Leer cantidad de jugadores
    if(!getline(archivo, linea)) return false;
    stringstream ssCant(linea);
    getline(ssCant, etiqueta, ';');
    getline(ssCant, valorTexto, ';');
    if(etiqueta != "JUGADORES" || !(stringstream(valorTexto) >> cantidadEsperada) || cantidadEsperada <= 0) {
        return false;
    }

    // Leer cada jugador: nombre;contrasena;saldo;estado
    while(getline(archivo, linea)) {
        if(linea.empty()) continue;

        stringstream datos(linea);
        string nombre, pass, saldoTexto, estadoTexto;
        int saldo;

        getline(datos, nombre, ';');
        getline(datos, pass, ';');
        getline(datos, saldoTexto, ';');
        getline(datos, estadoTexto, ';');

        if(!nombre.empty() && !pass.empty() && (stringstream(saldoTexto) >> saldo)) {
            nombres.push_back(nombre);
            contrasenas.push_back(pass);
            saldos.push_back(saldo);
            estado.push_back(estadoTexto == "ACTIVO" && saldo > 0);
        }
    }

    archivo.close();

    return (int)nombres.size() == cantidadEsperada;
}


// Funcion para consultar el historial de la partida guardada
void consultarHistorial() {

    int ronda = 1;

    vector<string> nombres;
    vector<string> contrasenas;
    vector<int> saldos;
    vector<bool> estado;

    // Cargar los datos del archivo
    if(!cargarPartida(ronda, nombres, contrasenas, saldos, estado)) {

        cout << "\nNo se encontro ningun historial de partida." << endl;
        pausar(1500);
        return;
    }

    // Mostrar la informacion guardada
    cout << "\n+=================================================+" << endl;
    cout << "|              HISTORIAL DE PARTIDA               |" << endl;
    cout << "+=================================================+" << endl;

    cout << "\nRonda guardada: " << ronda << endl;

    cout << "\n";
    cout << left << setw(20) << "Jugador"
         << right << setw(12) << "Saldo"
         << setw(15) << "Estado" << endl;

    cout << "-----------------------------------------------" << endl;

    for(size_t i = 0; i < nombres.size(); i++) {

        cout << left << setw(20) << nombres[i]
             << right << setw(12) << saldos[i]
             << setw(15) << (estado[i] ? "ACTIVO" : "INACTIVO")
             << endl;
    }

    cout << "-----------------------------------------------" << endl;

    pausar(3000);
}

// Funcion recursiva para avanzar los caballos
int avanzarCarrera(vector<int> &posiciones, vector<int> &avanceMin,
                   vector<int> &avanceMax, vector<string> &caballos,
                   int meta, int ronda) {

    int ganador = -1;
    float tiempoGanador = 2.0;

    cout << "\n+------------------------------------------+" << endl;
    cout << "|                RONDA " << setw(2) << ronda
         << "                    |" << endl;
    cout << "+------------------------------------------+" << endl;
    cout << left << setw(20) << "Caballo"
         << right << setw(12) << "Avance" << endl;
    cout << "--------------------------------------------" << endl;
    pausar(500);

    for(size_t i = 0; i < caballos.size(); i++) {

        int anterior = posiciones[i];

        int avance = rand() % (avanceMax[i] - avanceMin[i] + 1)
                     + avanceMin[i];

        posiciones[i] += avance;

        cout << left << setw(20) << caballos[i]
             << right << setw(5) << posiciones[i]
             << "/" << meta << endl;
        pausar(350);

        // Revisar si algun caballo llego a la meta
        if(posiciones[i] >= meta) {

            float tiempo = (float)(meta - anterior) / avance;

            if(ganador == -1 || tiempo < tiempoGanador) {
                ganador = i;
                tiempoGanador = tiempo;
            }
        }
    }

    pausar(1800);

    // Si algun caballo llego, termina la carrera
    if(ganador != -1) {
        return ganador;
    }

    // Si nadie ha llegado, comienza otra ronda
    return avanzarCarrera(posiciones, avanceMin, avanceMax,
                          caballos, meta, ronda + 1);
}


// Juego de carrera de caballos
int jugarCarreraCaballos(int &saldo, int &apuestaRealizada) {

    apuestaRealizada = 0;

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

    cout << "\n+==========================================+" << endl;
    cout << "|             CARRERA DE CABALLOS          |" << endl;
    cout << "+==========================================+" << endl;
    cout << "Saldo actual: " << saldo << endl;

    cout << "\nCABALLOS DISPONIBLES" << endl;
    cout << "--------------------------------------------" << endl;
    cout << left << setw(5) << "N."
         << setw(20) << "Caballo"
         << right << setw(12) << "Cuota" << endl;
    cout << "--------------------------------------------" << endl;

    for(size_t i = 0; i < caballos.size(); i++) {
        string cuotaTexto = "x" + to_string(cuotas[i]);
        cout << left << setw(5) << i + 1
             << setw(20) << caballos[i]
             << right << setw(12) << cuotaTexto << endl;
    }
    cout << "--------------------------------------------" << endl;

    // Seleccionar caballo
    int eleccion;

    do {
        cout << "\nSelecciona un caballo: ";
        eleccion = leerEntero();

        if(eleccion < 1 || eleccion > (int)caballos.size()) {
            cout << "Opcion no valida." << endl;
        }

    } while(eleccion < 1 || eleccion > (int)caballos.size());


    // Registrar apuesta
    int apuesta;
    bool valido = false;

    do {
        cout << "Cuanto deseas apostar?: ";
        apuesta = leerEntero();

        if(apuesta < 0) {
            cout << "Ingresa un numero valido." << endl;
        }
        else {
            valido = descontarSaldo(saldo, apuesta);
        }

    } while(!valido);

    apuestaRealizada = apuesta;


    // Preparar la carrera
    vector<int> posiciones(caballos.size(), 0);

    int meta = 40;

    cout << "\nPreparando caballos en la linea de salida..." << endl;
    pausar(1500);
    cout << "Comienza la carrera!" << endl;
    pausar(1200);

    int resultado = avanzarCarrera(posiciones, avanceMin, avanceMax,
                                   caballos, meta, 1);

    cout << "\n+==========================================+" << endl;
    cout << "|                 RESULTADO                |" << endl;
    cout << "+==========================================+" << endl;
    pausar(800);
    cout << "Caballo ganador: " << caballos[resultado] << endl;
    pausar(1200);

    // Revisar si el jugador gano
    if(resultado == eleccion - 1) {

        int premio = apuesta * cuotas[eleccion - 1];

        cout << "Ganaste! Premio: " << premio << endl;

        return premio;
    }
    else {

        cout << "Perdiste la apuesta de " << apuesta << "." << endl;

        return 0;
    }
}


//  BLACKJACK

// Crea la baraja de 52 cartas: 4 palos x 13 valores (numeros del 0 al 51)
// carta / 13 = palo, carta % 13 = valor
vector<int> crearMazo() {

    vector<int> mazo;

    for(int i = 0; i < 52; i++) {
        mazo.push_back(i);
    }

    return mazo;
}

// Baraja el mazo con numeros aleatorios (algoritmo Fisher-Yates)
void barajarMazo(vector<int> &mazo) {

    for(int i = mazo.size() - 1; i > 0; i--) {

        int j = rand() % (i + 1);

        int aux = mazo[i];
        mazo[i] = mazo[j];
        mazo[j] = aux;
    }
}

// Nombre de una carta, por ejemplo "K de Picas"
string nombreCarta(int carta) {

    vector<string> valores = {"A", "2", "3", "4", "5", "6", "7",
                              "8", "9", "10", "J", "Q", "K"};
    vector<string> palos = {"Corazones", "Diamantes", "Treboles", "Picas"};

    return valores[carta % 13] + " de " + palos[carta / 13];
}

// Valor de una carta: el As cuenta 11 (se ajusta despues) y J, Q, K valen 10
int valorCarta(int carta) {

    int v = carta % 13;

    if(v == 0) {
        return 11;
    }

    if(v >= 9) {
        return 10;
    }

    return v + 1;
}

// Funcion recursiva: suma los valores de la mano desde la posicion "indice"
// hasta el final y cuenta cuantos ases hay (cada As cuenta 11 por ahora)
int sumarMano(const vector<int> &mano, int indice, int &ases) {

    if(indice >= (int)mano.size()) {
        return 0;
    }

    int valor = valorCarta(mano[indice]);

    if(valor == 11) {
        ases++;
    }

    return valor + sumarMano(mano, indice + 1, ases);
}

// Puntaje de la mano: si se pasa de 21, cada As pasa de valer 11 a valer 1
int puntajeMano(const vector<int> &mano) {

    int ases = 0;
    int total = sumarMano(mano, 0, ases);

    while(total > 21 && ases > 0) {
        total -= 10;
        ases--;
    }

    return total;
}

// Muestra una mano. Si ocultarSegunda es true, la segunda carta se tapa
void mostrarMano(string titulo, const vector<int> &mano, bool ocultarSegunda) {

    cout << titulo << ": ";

    for(size_t i = 0; i < mano.size(); i++) {

        if(i > 0) {
            cout << ", ";
        }

        if(ocultarSegunda && i == 1) {
            cout << "[carta oculta]";
        }
        else {
            cout << nombreCarta(mano[i]);
        }
    }

    if(!ocultarSegunda) {
        cout << "  (puntaje: " << puntajeMano(mano) << ")";
    }

    cout << endl;
}

// Juego de blackjack
// Pide la apuesta, descuenta el saldo y devuelve el pago total (0 si pierde)
// Victoria paga 1:1 (apuesta x 2), blackjack natural paga 3:2, empate devuelve la apuesta
int jugarBlackjack(int &saldo, int &apuestaRealizada) {

    apuestaRealizada = 0;

    cout << "\n+==========================================+" << endl;
    cout << "|                 BLACKJACK                |" << endl;
    cout << "+==========================================+" << endl;
    cout << "Saldo actual: " << saldo << endl;

    // Registrar apuesta
    int apuesta;
    bool valido = false;

    do {
        cout << "Cuanto deseas apostar?: ";
        apuesta = leerEntero();

        if(apuesta < 0) {
            cout << "Ingresa un numero valido." << endl;
        }
        else {
            valido = descontarSaldo(saldo, apuesta);
        }

    } while(!valido);

    apuestaRealizada = apuesta;

    // Preparar y barajar la baraja
    vector<int> mazo = crearMazo();
    barajarMazo(mazo);

    vector<int> jugador;
    vector<int> banca;

    // Reparto inicial: jugador, banca, jugador, banca
    for(int i = 0; i < 2; i++) {

        jugador.push_back(mazo.back());
        mazo.pop_back();

        banca.push_back(mazo.back());
        mazo.pop_back();
    }

    cout << "\nRepartiendo cartas..." << endl;
    pausar(1300);

    mostrarMano("Tus cartas", jugador, false);
    pausar(900);
    mostrarMano("Banca     ", banca, true);
    pausar(1000);

    // Blackjack natural (21 con las dos primeras cartas)
    bool jugadorBJ = (puntajeMano(jugador) == 21);
    bool bancaBJ = (puntajeMano(banca) == 21);

    if(jugadorBJ || bancaBJ) {

        cout << "\nLa banca muestra sus cartas..." << endl;
        pausar(1400);
        mostrarMano("Banca     ", banca, false);
        pausar(1100);

        if(jugadorBJ && bancaBJ) {
            cout << "Empate: los dos tienen blackjack. Recuperas tu apuesta." << endl;
            return apuesta;
        }

        if(jugadorBJ) {
            int premio = apuesta * 5 / 2;
            cout << "BLACKJACK! Pago 3:2, premio: " << premio << endl;
            return premio;
        }

        cout << "La banca tiene blackjack. Perdiste la apuesta de " << apuesta << "." << endl;
        return 0;
    }

    // Turno del jugador: pedir carta o plantarse
    bool plantado = false;

    while(!plantado && puntajeMano(jugador) < 21) {

        cout << "\n1. Pedir carta" << endl;
        cout << "2. Plantarse" << endl;
        cout << "Selecciona una opcion: ";

        int opcion = leerEntero();

        if(opcion == 1) {

            jugador.push_back(mazo.back());
            mazo.pop_back();

            pausar(900);
            cout << "Sacaste: " << nombreCarta(jugador.back()) << endl;
            mostrarMano("Tus cartas", jugador, false);
            pausar(900);
        }
        else if(opcion == 2) {
            plantado = true;
        }
        else {
            cout << "Opcion no valida." << endl;
        }
    }

    int puntosJugador = puntajeMano(jugador);

    if(puntosJugador > 21) {
        pausar(1000);
        cout << "\nTe pasaste de 21. Perdiste la apuesta de " << apuesta << "." << endl;
        return 0;
    }

    if(puntosJugador == 21) {
        cout << "\nTienes 21, te plantas automaticamente." << endl;
        pausar(1100);
    }

    // Turno automatico de la banca: pide carta hasta llegar a 17 o mas
    cout << "\n--- Turno de la banca ---" << endl;
    pausar(1300);
    mostrarMano("Banca     ", banca, false);
    pausar(1400);

    while(puntajeMano(banca) < 17) {

        banca.push_back(mazo.back());
        mazo.pop_back();

        cout << "La banca saca: " << nombreCarta(banca.back())
             << "  (puntaje: " << puntajeMano(banca) << ")" << endl;
        pausar(1600);
    }

    int puntosBanca = puntajeMano(banca);

    // Determinar el ganador
    cout << "\nTu puntaje: " << puntosJugador
         << " | Banca: " << puntosBanca << endl;
    pausar(1200);

    if(puntosBanca > 21) {
        int premio = apuesta * 2;
        cout << "La banca se paso de 21. Ganaste! Premio: " << premio << endl;
        return premio;
    }

    if(puntosJugador > puntosBanca) {
        int premio = apuesta * 2;
        cout << "Ganaste! Premio: " << premio << endl;
        return premio;
    }

    if(puntosJugador == puntosBanca) {
        cout << "Empate. Recuperas tu apuesta de " << apuesta << "." << endl;
        return apuesta;
    }

    cout << "La banca gana. Perdiste la apuesta de " << apuesta << "." << endl;
    return 0;
}


//RULETA EUROPEA

// Devuelve el color de un numero: "verde", "rojo" o "negro"
string colorRuleta(int numero, const vector<int> &rojos) {

    if(numero == 0) {
        return "verde";
    }

    for(size_t i = 0; i < rojos.size(); i++) {
        if(rojos[i] == numero) {
            return "rojo";
        }
    }

    return "negro";
}

// Lee la cuota desde Datos/cuotas.txt (formato: juego;tipo;valor;cuota)
// Si no encuentra el archivo o la linea, usa la cuota por defecto
int cuotaRuleta(string tipo, string valor, int cuotaDefecto) {

    ifstream archivo("Datos/cuotas.txt");
    string linea;

    while(getline(archivo, linea)) {

        stringstream datos(linea);

        string juego, tipoLinea, valorLinea;
        int cuota;

        getline(datos, juego, ';');
        getline(datos, tipoLinea, ';');
        getline(datos, valorLinea, ';');

        if(datos >> cuota && juego == "Ruleta" && tipoLinea == tipo &&
           (valorLinea == valor || valorLinea == "*")) {
            return cuota;
        }
    }

    return cuotaDefecto;
}

// Muestra el tablero 3x12 (el 0 va aparte) y marca el numero ganador con [ ]
// R = rojo, N = negro
void mostrarTablero(int tablero[3][12], const vector<int> &rojos, int ganador) {

    cout << endl;

    if(ganador == 0) {
        cout << "[ 0 verde ]" << endl;
    }
    else {
        cout << "  0 verde" << endl;
    }

    for(int f = 0; f < 3; f++) {

        for(int c = 0; c < 12; c++) {

            int n = tablero[f][c];
            char letra = (colorRuleta(n, rojos) == "rojo") ? 'R' : 'N';

            cout << (n == ganador ? '[' : ' ')
                 << setw(2) << n << letra
                 << (n == ganador ? ']' : ' ');
        }

        cout << endl;
    }
}

// Juego de ruleta europea (0 a 36)
// Pide la apuesta, descuenta el saldo y devuelve el pago total (0 si pierde)
int jugarRuleta(int &saldo, int &apuestaRealizada) {

    apuestaRealizada = 0;

    // Matriz 3x12 con los numeros del 1 al 36
    int tablero[3][12];

    for(int f = 0; f < 3; f++) {
        for(int c = 0; c < 12; c++) {
            tablero[f][c] = c * 3 + (3 - f);
        }
    }

    // Vector con los numeros rojos de la ruleta europea
    vector<int> rojos = {1, 3, 5, 7, 9, 12, 14, 16, 18,
                         19, 21, 23, 25, 27, 30, 32, 34, 36};

    cout << "\n+==========================================+" << endl;
    cout << "|              RULETA EUROPEA              |" << endl;
    cout << "+==========================================+" << endl;
    cout << "Saldo actual: " << saldo << endl;

    mostrarTablero(tablero, rojos, -1);

    cout << "\nTipo de apuesta:" << endl;
    cout << "1. Numero especifico (0-36)" << endl;
    cout << "2. Color (rojo, negro o verde)" << endl;
    cout << "3. Par o impar" << endl;

    int tipo;

    do {
        cout << "Selecciona una opcion: ";
        tipo = leerEntero();

        if(tipo < 1 || tipo > 3) {
            cout << "Opcion no valida." << endl;
        }

    } while(tipo < 1 || tipo > 3);

    int numeroElegido = -1;
    string eleccion;     // "rojo", "negro", "verde", "par" o "impar"
    string tipoCuota;    // "numero", "color" o "par_impar"
    string valorCuota;
    int cuotaDefecto;

    // Elegir a que se apuesta
    if(tipo == 1) {

        do {
            cout << "Numero al que apuestas (0-36): ";
            numeroElegido = leerEntero();

            if(numeroElegido < 0 || numeroElegido > 36) {
                cout << "Numero no valido." << endl;
            }

        } while(numeroElegido < 0 || numeroElegido > 36);

        tipoCuota = "numero";
        valorCuota = "*";
        cuotaDefecto = 36;
    }
    else if(tipo == 2) {

        int color;

        cout << "1. Rojo   2. Negro   3. Verde" << endl;

        do {
            cout << "Color: ";
            color = leerEntero();

            if(color < 1 || color > 3) {
                cout << "Opcion no valida." << endl;
            }

        } while(color < 1 || color > 3);

        if(color == 1) {
            eleccion = "rojo";
        }
        else if(color == 2) {
            eleccion = "negro";
        }
        else {
            eleccion = "verde";
        }

        tipoCuota = "color";
        valorCuota = eleccion;
        cuotaDefecto = (eleccion == "verde") ? 36 : 2;
    }
    else {

        int paridad;

        cout << "1. Par   2. Impar" << endl;

        do {
            cout << "Opcion: ";
            paridad = leerEntero();

            if(paridad < 1 || paridad > 2) {
                cout << "Opcion no valida." << endl;
            }

        } while(paridad < 1 || paridad > 2);

        eleccion = (paridad == 1) ? "par" : "impar";

        tipoCuota = "par_impar";
        valorCuota = eleccion;
        cuotaDefecto = 2;
    }

    // Registrar apuesta
    int apuesta;
    bool valido = false;

    do {
        cout << "Cuanto deseas apostar?: ";
        apuesta = leerEntero();

        if(apuesta < 0) {
            cout << "Ingresa un numero valido." << endl;
        }
        else {
            valido = descontarSaldo(saldo, apuesta);
        }

    } while(!valido);

    apuestaRealizada = apuesta;

    // Giro aleatorio (0 a 36)
    cout << "\nLa bola gira..." << endl;
    pausar(2500);

    int giro = rand() % 37;
    string colorGiro = colorRuleta(giro, rojos);

    mostrarTablero(tablero, rojos, giro);
    pausar(900);

    cout << "\nSalio el " << giro << " (" << colorGiro << ")" << endl;
    pausar(1300);

    // Determinar si gano
    bool gana = false;

    if(tipo == 1) {
        gana = (giro == numeroElegido);
    }
    else if(tipo == 2) {
        gana = (colorGiro == eleccion);
    }
    else {
        if(giro == 0) {
            cout << "El 0 no es par ni impar." << endl;
        }
        else {
            string paridadGiro = (giro % 2 == 0) ? "par" : "impar";
            gana = (paridadGiro == eleccion);
        }
    }

    // Calcular el pago
    if(gana) {

        int cuota = cuotaRuleta(tipoCuota, valorCuota, cuotaDefecto);
        int premio = apuesta * cuota;

        cout << "Ganaste! Cuota x" << cuota << ", premio: " << premio << endl;
        return premio;
    }

    cout << "Perdiste la apuesta de " << apuesta << "." << endl;
    return 0;
}


// DADOS

int jugarDados(int &saldo, int &apuestaRealizada) {

    apuestaRealizada = 0;

    // Dados
    vector<int> dados = {1, 2, 3, 4, 5, 6}; // caras

    int mdados[6][6];

    // fila --> dado 1, columna --> dado 2
    for(int fila = 0; fila < 6; fila++) {
        for(int colum = 0; colum < 6; colum++) {
            mdados[fila][colum] = dados[fila] + dados[colum];
        }
    }

    // variables cuotas
    vector<int> cuotaSumas(11, 0);

    int cuotaPar = 0;
    int cuotaImpar = 0;

    int cuotaBajo = 0;
    int cuotaMedio = 0;
    int cuotaAlto = 0;

    // leer el archivo cuotas
    ifstream archivo("Datos/cuotas.txt");
    if(!archivo) {
        cout << "Error al abrir el archivo de cuotas." << endl;
        return 0;
    }

    string linea;

    while(getline(archivo, linea)) {
        stringstream ss(linea);
        string juego, tipo, seleccion, cuotaTexto;

        getline(ss, juego, ';');
        getline(ss, tipo, ';');
        getline(ss, seleccion, ';');
        getline(ss, cuotaTexto, ';');

        if(juego == "Dados") {

            stringstream convertirCuota(cuotaTexto);
            int cuota;

            if(!(convertirCuota >> cuota) || cuota <= 0) {
                continue;
            }

            if(tipo == "suma") {
                stringstream convertirNumero(seleccion);
                int numero;

                if(convertirNumero >> numero && numero >= 2 && numero <= 12) {
                    cuotaSumas[numero - 2] = cuota;
                }
            }
            else if(tipo == "par_impar") {
                if(seleccion == "par") {
                    cuotaPar = cuota;
                }
                else if(seleccion == "impar") {
                    cuotaImpar = cuota;
                }
            }
            else if(tipo == "rango") {
                if(seleccion == "bajo") {
                    cuotaBajo = cuota;
                }
                else if(seleccion == "medio") {
                    cuotaMedio = cuota;
                }
                else if(seleccion == "alto") {
                    cuotaAlto = cuota;
                }
            }
        }
    }
    archivo.close();

    // Comprobar que se hayan cargado todas las cuotas
    bool cuotasValidas = (cuotaPar > 0 && cuotaImpar > 0 &&
                          cuotaBajo > 0 && cuotaMedio > 0 &&
                          cuotaAlto > 0);

    for(size_t i = 0; i < cuotaSumas.size(); i++) {
        if(cuotaSumas[i] <= 0) {
            cuotasValidas = false;
        }
    }
    if(!cuotasValidas) {
        cout << "Error: faltan cuotas de Dados en el archivo." << endl;
        return 0;
    }

    cout << "\n+==========================================+" << endl;
    cout << "|                   DADOS                  |" << endl;
    cout << "+==========================================+" << endl;
    cout << "Saldo actual: " << saldo << endl;

    int opcion;

    do {
        cout << "\nTipos de apuesta:" << endl;
        cout << "1. Resultado especifico de la suma (2-12)" << endl;
        cout << "2. Resultado de la suma: par o impar" << endl;
        cout << "3. Rangos de resultado de la suma" << endl;
        cout << "Selecciona una opcion: ";
        opcion = leerEntero();

        if(opcion < 1 || opcion > 3) {
            cout << "Opcion no valida." << endl;
        }
    } while(opcion < 1 || opcion > 3);

    int seleccion;

    if(opcion == 1) {

        do {
            cout << "Suma a la que apuestas (2-12): ";
            seleccion = leerEntero();

            if(seleccion < 2 || seleccion > 12) {
                cout << "Numero no valido." << endl;
            }
        } while(seleccion < 2 || seleccion > 12);

    }
    else if(opcion == 2) {

        cout << "1. Par   2. Impar" << endl;

        do {
            cout << "Opcion: ";
            seleccion = leerEntero();

            if(seleccion != 1 && seleccion != 2) {
                cout << "Opcion no valida." << endl;
            }
        } while(seleccion != 1 && seleccion != 2);

    }
    else {

        cout << "1. Bajo (2-5)   2. Medio (6-8)   3. Alto (9-12)" << endl;

        do {
            cout << "Opcion: ";
            seleccion = leerEntero();

            if(seleccion < 1 || seleccion > 3) {
                cout << "Opcion no valida." << endl;
            }
        } while(seleccion < 1 || seleccion > 3);
    }

    // Registrar apuesta
    int apuesta;
    bool valido = false;

    do {
        cout << "Cuanto deseas apostar?: ";
        apuesta = leerEntero();

        if(apuesta < 0) {
            cout << "Ingresa un numero valido." << endl;
        }
        else {
            valido = descontarSaldo(saldo, apuesta);
        }

    } while(!valido);

    apuestaRealizada = apuesta;

    cout << "\nLos dados estan rodando..." << endl;
    pausar(2200);

    int dado1 = rand() % 6 + 1;
    int dado2 = rand() % 6 + 1;

    // suma de los dados
    int suma = mdados[dado1 - 1][dado2 - 1];

    // resultado de los dados
    cout << "\n+==========================================+" << endl;
    cout << "|                 RESULTADO                |" << endl;
    cout << "+==========================================+" << endl;
    cout << "Primer dado: " << dado1 << endl;
    pausar(900);
    cout << "Segundo dado: " << dado2 << endl;
    pausar(900);
    cout << "La suma de los dados es: " << suma << endl;
    pausar(1200);

    // gano/perdio
    bool ganador = false;
    int premio = 0;
    int cuotaAplicada = 0;

    // suma especifica
    if(opcion == 1) {
        if(suma == seleccion) {
            ganador = true;
            cuotaAplicada = cuotaSumas[seleccion - 2];
            premio = apuesta * cuotaAplicada;
        }
    }

    // 1 par o 2 impar
    if(opcion == 2) {
        if(seleccion == 1 && suma % 2 == 0) {
            ganador = true;
            cuotaAplicada = cuotaPar;
            premio = apuesta * cuotaAplicada;
        }
        else if(seleccion == 2 && suma % 2 != 0) {
            ganador = true;
            cuotaAplicada = cuotaImpar;
            premio = apuesta * cuotaAplicada;
        }
    }

    // rangos
    if(opcion == 3) {
        if(seleccion == 1 && suma >= 2 && suma <= 5) {
            ganador = true;
            cuotaAplicada = cuotaBajo;
            premio = apuesta * cuotaAplicada;
        }
        else if(seleccion == 2 && suma >= 6 && suma <= 8) {
            ganador = true;
            cuotaAplicada = cuotaMedio;
            premio = apuesta * cuotaAplicada;
        }
        else if(seleccion == 3 && suma >= 9 && suma <= 12) {
            ganador = true;
            cuotaAplicada = cuotaAlto;
            premio = apuesta * cuotaAplicada;
        }
    }

    if(ganador) {
        cout << "Ganaste! Cuota x" << cuotaAplicada << ", premio: " << premio << endl;
        return premio;
    }

    cout << "Perdiste la apuesta de " << apuesta << "." << endl;
    return 0;
}


// TRAGAMONEDAS

int jugarTragamonedas(int &saldo, int &apuestaRealizada) {

    apuestaRealizada = 0;

    vector<string> simbolos;
    vector<int> multiplicadores;

    ifstream archivo("Datos/simbolos.txt");

    if(!archivo) {
        cout << "Error al abrir el archivo de simbolos." << endl;
        return 0;
    }

    string linea;

    // Leer los simbolos; acepta formato Simbolo;cuota o Simbolo cuota
    while(getline(archivo, linea)) {

        if(linea.empty()) {
            continue;
        }

        string simbolo;
        string cuotaTexto;
        stringstream datos(linea);

        if(linea.find(';') != string::npos) {
            getline(datos, simbolo, ';');
            getline(datos, cuotaTexto, ';');
        }
        else {
            datos >> simbolo >> cuotaTexto;
        }

        stringstream convertir(cuotaTexto);
        int multiplicador;

        if(!simbolo.empty() && convertir >> multiplicador && multiplicador > 0) {
            simbolos.push_back(simbolo);
            multiplicadores.push_back(multiplicador);
        }
    }
    archivo.close();

    if(simbolos.empty()) {
        cout << "No hay simbolos disponibles." << endl;
        return 0;
    }

    cout << "\n+==========================================+" << endl;
    cout << "|               TRAGAMONEDAS               |" << endl;
    cout << "+==========================================+" << endl;
    cout << "Saldo actual: " << saldo << endl;

    // Registrar apuesta
    int apuesta;
    bool valido = false;
    int premiototal = 0;

    do {
        cout << "Cuanto deseas apostar?: ";
        apuesta = leerEntero();

        if(apuesta < 0) {
            cout << "Ingresa un numero valido." << endl;
        }
        else {
            valido = descontarSaldo(saldo, apuesta);
        }

    } while(!valido);

    apuestaRealizada = apuesta;

    // matriz 3 x 3 y aleatoriedad
    string maquina[3][3];

    for(int fila = 0; fila < 3; fila++) {
        for(int colum = 0; colum < 3; colum++) {
            int posicion = rand() % simbolos.size();
            maquina[fila][colum] = simbolos[posicion];
        }
    }

    // verificacion ganar/perder
    bool ganador = false;
    bool posicionesganadoras[3][3] = {false};
    vector<string> resultados;

    for(int fila = 0; fila < 3; fila++) {

        if(maquina[fila][0] == maquina[fila][1] && maquina[fila][0] == maquina[fila][2]) {
            resultados.push_back("Linea horizontal en la fila " + to_string(fila + 1));

            ganador = true;
            posicionesganadoras[fila][0] = true;
            posicionesganadoras[fila][1] = true;
            posicionesganadoras[fila][2] = true;

            string simbologanador = maquina[fila][0];

            for(size_t i = 0; i < simbolos.size(); i++) {
                if(simbolos[i] == simbologanador) {
                    int premio = apuesta * multiplicadores[i];
                    premiototal += premio;
                    resultados.push_back("Cuota x" + to_string(multiplicadores[i]) + ", premio: " + to_string(premio));
                }
            }
        }
    }

    for(int colum = 0; colum < 3; colum++) {

        if(maquina[0][colum] == maquina[1][colum] && maquina[0][colum] == maquina[2][colum]) {
            resultados.push_back("Linea vertical en la columna " + to_string(colum + 1));

            ganador = true;
            posicionesganadoras[0][colum] = true;
            posicionesganadoras[1][colum] = true;
            posicionesganadoras[2][colum] = true;

            string simbologanador = maquina[0][colum];

            for(size_t i = 0; i < simbolos.size(); i++) {
                if(simbolos[i] == simbologanador) {
                    int premio = apuesta * multiplicadores[i];
                    premiototal += premio;
                    resultados.push_back("Cuota x" + to_string(multiplicadores[i]) + ", premio: " + to_string(premio));
                }
            }
        }
    }

    if(maquina[1][1] == maquina[0][0] && maquina[1][1] == maquina[2][2]) {
        resultados.push_back("Linea en la diagonal principal");

        ganador = true;
        posicionesganadoras[1][1] = true;
        posicionesganadoras[0][0] = true;
        posicionesganadoras[2][2] = true;

        string simbologanador = maquina[1][1];

        for(size_t i = 0; i < simbolos.size(); i++) {
            if(simbolos[i] == simbologanador) {
                int premio = apuesta * multiplicadores[i];
                premiototal += premio;
                resultados.push_back("Cuota x" + to_string(multiplicadores[i]) + ", premio: " + to_string(premio));
            }
        }
    }

    if(maquina[1][1] == maquina[2][0] && maquina[1][1] == maquina[0][2]) {
        resultados.push_back("Linea en la diagonal secundaria");

        ganador = true;
        posicionesganadoras[1][1] = true;
        posicionesganadoras[2][0] = true;
        posicionesganadoras[0][2] = true;

        string simbologanador = maquina[1][1];

        for(size_t i = 0; i < simbolos.size(); i++) {
            if(simbolos[i] == simbologanador) {
                int premio = apuesta * multiplicadores[i];
                premiototal += premio;
                resultados.push_back("Cuota x" + to_string(multiplicadores[i]) + ", premio: " + to_string(premio));
            }
        }
    }

    // mostrar el tragamonedas fila por fila
    cout << "\nGirando rodillos..." << endl;
    pausar(1400);

    for(int fila = 0; fila < 3; fila++) {
        cout << "+--------------+--------------+--------------+" << endl;

        for(int colum = 0; colum < 3; colum++) {

            string contenido = maquina[fila][colum];

            if(posicionesganadoras[fila][colum]) {
                contenido = "*" + contenido + "*";
            }
            cout << "| " << left << setw(12) << contenido << " ";
        }
        cout << "|" << endl;
        pausar(1100);
    }
    cout << "+--------------+--------------+--------------+" << endl;
    cout << endl;
    pausar(1100);

    for(size_t i = 0; i < resultados.size(); i++) {
        cout << resultados[i] << endl;
    }

    if(ganador) {
        cout << "Ganaste! Premio total: " << premiototal << endl;
        return premiototal;
    }

    cout << "Perdiste la apuesta de " << apuesta << "." << endl;
    return 0;
}


// Ciclo principal de rondas y turnos de una partida (nueva o cargada)
void ejecutarPartida(int &ronda,
                     int turnoInicial,
                     vector<string> &nombres,
                     vector<string> &contrasenas,
                     vector<int> &saldos,
                     vector<bool> &estado) {

    int cantidad = nombres.size();
    bool partida = true;
    bool modoSolo = (cantidad == 1);

    while(partida) {

        cout << "\n==========================================" << endl;
        cout << "  RONDA " << ronda << " de " << MAX_RONDAS
             << "  |  Meta: " << META_CREDITOS << " creditos" << endl;
        cout << "==========================================" << endl;
        pausar(900);


        // Turno de cada jugador (todos completan su turno antes de cerrar la ronda)
        for(int i = turnoInicial; i < cantidad; i++) {

            if(estado[i]) {

                if(saldos[i] <= 0) {
                    estado[i] = false;
                    cout << nombres[i]
                         << " se ha quedado sin dinero." << endl;
                    pausar(1200);
                    continue;
                }

                bool turnoTerminado = false;

                while(!turnoTerminado) {

                    int opcionJuego;
                    int premio = 0;
                    int apuestaRealizada = 0;
                    string nombreJuego = "";

                    cout << "\n+------------------------------------------+" << endl;
                    cout << "| TURNO DE: " << left << setw(31) << nombres[i] << "|" << endl;
                    cout << "+------------------------------------------+" << endl;
                    cout << "Saldo actual: " << saldos[i] << " creditos" << endl;

                    do {
                        cout << "\n1. Blackjack" << endl;
                        cout << "2. Ruleta" << endl;
                        cout << "3. Carrera de caballos" << endl;
                        cout << "4. Dados" << endl;
                        cout << "5. Tragamonedas" << endl;
                        cout << "6. Guardar partida" << endl;
                        cout << "7. Salir de la partida" << endl;
                        cout << "Selecciona una opcion: ";

                        opcionJuego = leerEntero();

                        if(opcionJuego < 1 || opcionJuego > 7) {
                            cout << "Opcion no valida. Intenta nuevamente." << endl;
                        }
                    } while(opcionJuego < 1 || opcionJuego > 7);

                    // Seleccionar el juego o accion
                    switch(opcionJuego) {

                        case 1:
                            nombreJuego = "Blackjack";
                            premio = jugarBlackjack(saldos[i], apuestaRealizada);
                            turnoTerminado = true;
                            break;

                        case 2:
                            nombreJuego = "Ruleta";
                            premio = jugarRuleta(saldos[i], apuestaRealizada);
                            turnoTerminado = true;
                            break;

                        case 3:
                            nombreJuego = "Carrera de caballos";
                            premio = jugarCarreraCaballos(saldos[i], apuestaRealizada);
                            turnoTerminado = true;
                            break;

                        case 4:
                            nombreJuego = "Dados";
                            premio = jugarDados(saldos[i], apuestaRealizada);
                            turnoTerminado = true;
                            break;

                        case 5:
                            nombreJuego = "Tragamonedas";
                            premio = jugarTragamonedas(saldos[i], apuestaRealizada);
                            turnoTerminado = true;
                            break;

                        case 6: {
                            // Preguntar a cada jugador activo si desea guardar y retomar despues
                            bool todosAceptan = true;

                            cout << "\n--- CONFIRMACION PARA GUARDAR Y SALIR ---" << endl;
                            for(int j = 0; j < cantidad; j++) {
                                if(estado[j] && saldos[j] > 0) {
                                    char resp;
                                    cout << nombres[j] << ", deseas guardar y retomar la partida despues? (s/n): ";
                                    cin >> resp;

                                    if(resp != 's' && resp != 'S') {
                                        todosAceptan = false;
                                    }
                                }
                            }

                            if(todosAceptan) {
                                if(guardarPartida(ronda, i, nombres, contrasenas, saldos, estado)) {
                                    cout << "\nPartida guardada en 'Registros/partida.txt'." << endl;
                                }
                                cout << "Regresando al menu principal..." << endl;
                                pausar(1500);
                                return;
                            }
                            else {
                                cout << "\nNo todos los jugadores aceptaron salir. La partida continua." << endl;
                                pausar(1200);
                            }
                            break;
                        }

                        case 7:
                            estado[i] = false;
                            cout << nombres[i]
                                 << " ha salido de la partida." << endl;
                            turnoTerminado = true;
                            break;

                        default:
                            cout << "Opcion no valida." << endl;
                    }

                    // Si se jugo una apuesta, sumar premio y registrar en el historial
                    if(turnoTerminado && apuestaRealizada > 0) {
                        saldos[i] += premio;

                        string resultadoTxt = "Perdio";
                        if(premio > apuestaRealizada) {
                            resultadoTxt = "Gano";
                        }
                        else if(premio == apuestaRealizada) {
                            resultadoTxt = "Empate";
                        }

                        registrarHistorial(ronda, nombres[i], nombreJuego,
                                           apuestaRealizada, resultadoTxt,
                                           premio, saldos[i]);
                    }
                }

                pausar(2200);
            }
        }

        // A partir de la siguiente ronda todos empiezan desde el jugador 0
        turnoInicial = 0;


        // Mostrar los saldos al terminar la ronda
        cout << "\n+==========================================+" << endl;
        cout << "|             ESTADO DE LA PARTIDA         |" << endl;
        cout << "+==========================================+" << endl;

        cout << left << setw(25) << "Jugador"
             << right << setw(15) << "Saldo" << endl;
        cout << "--------------------------------------------" << endl;

        for(int i = 0; i < cantidad; i++) {

            cout << left << setw(25) << nombres[i]
                 << right << setw(15) << saldos[i] << endl;
        }
        pausar(2000);


        // Revisar cuantos jugadores siguen activos y quienes alcanzaron la meta
        int activos = 0;
        int ganador = -1;
        int maxSaldoMeta = -1;
        vector<string> ganadoresMeta;

        for(int i = 0; i < cantidad; i++) {

            if(estado[i] && saldos[i] > 0) {
                activos++;
                ganador = i;

                if(saldos[i] >= META_CREDITOS) {
                    if(saldos[i] > maxSaldoMeta) {
                        maxSaldoMeta = saldos[i];
                        ganadoresMeta.clear();
                        ganadoresMeta.push_back(nombres[i]);
                    }
                    else if(saldos[i] == maxSaldoMeta) {
                        ganadoresMeta.push_back(nombres[i]);
                    }
                }
            }
            else if(estado[i] && saldos[i] <= 0) {
                estado[i] = false;
            }
        }


        // Revisar condiciones de finalizacion al cierre de la ronda
        if(!ganadoresMeta.empty()) {

            cout << "\nMeta alcanzada!" << endl;

            if(ganadoresMeta.size() == 1) {
                cout << "Ganador: " << ganadoresMeta[0]
                     << " (alcanzo " << META_CREDITOS << " creditos)." << endl;
                cout << "Saldo final: " << maxSaldoMeta << endl;
            }
            else {
                cout << "Empate en la meta con " << maxSaldoMeta << " creditos entre: ";
                for(size_t i = 0; i < ganadoresMeta.size(); i++) {
                    if(i > 0) cout << ", ";
                    cout << ganadoresMeta[i];
                }
                cout << "." << endl;
            }

            partida = false;
        }
        else if(activos == 0) {

            cout << "\nLa partida ha terminado." << endl;
            cout << "No quedan jugadores activos." << endl;

            partida = false;
        }
        else if(activos == 1 && !modoSolo) {

            cout << "\nTenemos un ganador!" << endl;
            cout << "Ganador: " << nombres[ganador] << endl;
            cout << "Saldo final: " << saldos[ganador] << endl;

            partida = false;
        }
        else if(ronda >= MAX_RONDAS) {

            cout << "\nSe alcanzo el limite de " << MAX_RONDAS << " rondas!" << endl;

            int maxSaldo = -1;
            vector<string> lideres;

            for(int i = 0; i < cantidad; i++) {
                if(estado[i] && saldos[i] > 0) {
                    if(saldos[i] > maxSaldo) {
                        maxSaldo = saldos[i];
                        lideres.clear();
                        lideres.push_back(nombres[i]);
                    }
                    else if(saldos[i] == maxSaldo) {
                        lideres.push_back(nombres[i]);
                    }
                }
            }

            if(lideres.size() == 1) {
                cout << "Ganador por mayor saldo: " << lideres[0] << endl;
                cout << "Saldo final: " << maxSaldo << endl;
            }
            else if(lideres.size() > 1) {
                cout << "Empate en el primer lugar con " << maxSaldo << " creditos entre: ";
                for(size_t i = 0; i < lideres.size(); i++) {
                    if(i > 0) cout << ", ";
                    cout << lideres[i];
                }
                cout << "." << endl;
            }

            partida = false;
        }

        ronda++;
        guardarPartida(ronda, 0, nombres, contrasenas, saldos, estado);
    }
}


// Funcion principal

int main() {

    srand(time(0));

    int opcion;

    do {

        cout << "\n+==========================================+" << endl;
        cout << "|              CASA DE APUESTAS            |" << endl;
        cout << "+==========================================+" << endl;
        cout << "1. Nueva partida" << endl;
        cout << "2. Continuar partida guardada" << endl;
        cout << "3. Consultar historial" << endl;
        cout << "4. Salir" << endl;
        cout << "--------------------------------------------" << endl;
        cout << "Selecciona una opcion: ";

        opcion = leerEntero();


        // Crear nueva partida
        if(opcion == 1) {

            vector<string> nombres;
            vector<string> contrasenas;
            vector<int> saldos;
            vector<bool> estado;

            int cantidad;

            do {
                cout << "\nCantidad de jugadores (1-4): ";
                cantidad = leerEntero();

                if(cantidad < 1 || cantidad > 4) {
                    cout << "Cantidad no valida." << endl;
                }

            } while(cantidad < 1 || cantidad > 4);


            // Registrar los nombres y contrasenas individuales de los jugadores
            char confirmar;

            do {

                nombres.clear();
                contrasenas.clear();
                saldos.clear();
                estado.clear();

                cin.ignore(1000, '\n');

                for(int i = 0; i < cantidad; i++) {

                    string nombre;

                    do {
                        cout << "\nNombre del jugador " << i + 1 << ": ";
                        getline(cin, nombre);

                        if(nombre.empty() || nombre.find(';') != string::npos) {
                            cout << "Nombre no valido (no puede estar vacio ni contener ';')." << endl;
                        }
                    } while(nombre.empty() || nombre.find(';') != string::npos);

                    // Crear y verificar contrasena del jugador
                    string pass1, pass2;

                    do {
                        cout << "Crea una contrasena para " << nombre << ": ";
                        getline(cin, pass1);

                        if(pass1.empty() || pass1.find(';') != string::npos) {
                            cout << "Contrasena no valida (no puede estar vacia ni contener ';')." << endl;
                            continue;
                        }

                        cout << "Confirma la contrasena para " << nombre << ": ";
                        getline(cin, pass2);

                        if(pass1 != pass2) {
                            cout << "Las contrasenas no coinciden. Intenta nuevamente." << endl;
                        }

                    } while(pass1.empty() || pass1.find(';') != string::npos || pass1 != pass2);

                    nombres.push_back(nombre);
                    contrasenas.push_back(pass1);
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

                cout << "\nReglas: gana el primero en llegar a " << META_CREDITOS
                     << " creditos o quien lidere al completar " << MAX_RONDAS << " rondas." << endl;
                cout << "Los datos son correctos? (s/n): ";
                cin >> confirmar;

            } while(confirmar != 's' && confirmar != 'S');

            int ronda = 1;

            // Reiniciar historial de apuestas y guardar estado inicial
            reiniciarHistorial();

            if(guardarPartida(ronda, 0, nombres, contrasenas, saldos, estado)) {
                cout << "\nPartida guardada en 'Registros/partida.txt'." << endl;
            }
            pausar(1200);

            ejecutarPartida(ronda, 0, nombres, contrasenas, saldos, estado);
        }


        // Continuar partida guardada verificando usuario y contrasena de cada jugador activo
        else if(opcion == 2) {

            int ronda = 1;
            int turno = 0;
            vector<string> nombres;
            vector<string> contrasenas;
            vector<int> saldos;
            vector<bool> estado;

            if(!cargarPartida(ronda, turno, nombres, contrasenas, saldos, estado)) {
                cout << "\nNo se encontro ninguna partida guardada en 'Registros/partida.txt'." << endl;
                pausar(1200);
                continue;
            }

            // Verificar cuantos jugadores activos quedan en la partida guardada
            int activos = 0;
            bool metaAlcanzada = false;

            for(size_t i = 0; i < nombres.size(); i++) {
                if(estado[i] && saldos[i] > 0) {
                    activos++;
                }
                if(saldos[i] >= META_CREDITOS) {
                    metaAlcanzada = true;
                }
            }

            if(activos == 0 || (activos == 1 && nombres.size() > 1) || metaAlcanzada || ronda > MAX_RONDAS) {
                cout << "\nLa partida guardada ya ha finalizado. Inicia una nueva partida." << endl;
                pausar(1200);
                continue;
            }

            cout << "\n+==========================================+" << endl;
            cout << "|         REANUDAR PARTIDA GUARDADA        |" << endl;
            cout << "+==========================================+" << endl;
            cout << "Ronda guardada: " << ronda << " de " << MAX_RONDAS
                 << " | Jugadores activos: " << activos << endl;
            cout << "Cada jugador activo debe ingresar su usuario y contrasena." << endl;

            cin.ignore(1000, '\n');

            vector<bool> autenticado(nombres.size(), false);
            bool cancelado = false;

            for(int k = 0; k < activos; k++) {

                bool accesoConcedido = false;

                while(!accesoConcedido && !cancelado) {

                    string usuarioIngresado, passIngresada;

                    cout << "\nJugador activo " << k + 1
                         << " - Usuario (o 0 para volver al menu): ";
                    getline(cin, usuarioIngresado);

                    if(usuarioIngresado == "0") {
                        cancelado = true;
                        break;
                    }

                    cout << "Contrasena: ";
                    getline(cin, passIngresada);

                    bool yaLogueado = false;

                    for(size_t i = 0; i < nombres.size(); i++) {
                        if(nombres[i] == usuarioIngresado &&
                           contrasenas[i] == passIngresada &&
                           estado[i] && saldos[i] > 0) {

                            if(autenticado[i]) {
                                yaLogueado = true;
                            }
                            else {
                                autenticado[i] = true;
                                accesoConcedido = true;
                                cout << "Acceso verificado: " << nombres[i]
                                     << " (Saldo: " << saldos[i] << " creditos)." << endl;
                            }
                            break;
                        }
                    }

                    if(yaLogueado) {
                        cout << "Ese jugador ya inicio sesion. Ingresa el siguiente jugador." << endl;
                    }
                    else if(!accesoConcedido) {
                        cout << "Usuario o contrasena incorrectos, o el jugador ya no esta activo." << endl;
                    }
                }

                if(cancelado) {
                    break;
                }
            }

            if(!cancelado) {
                cout << "\nAutenticacion completada. Retomando partida..." << endl;
                pausar(1300);
                ejecutarPartida(ronda, turno, nombres, contrasenas, saldos, estado);
            }
        }


        else if(opcion == 3) {
            consultarHistorial();
        }

        else if(opcion != 4) {
            cout << "\nOpcion no valida." << endl;
        }

    } while(opcion != 4);


    cout << "\nGracias por jugar en Casa de Apuestas." << endl;

    return 0;
}
