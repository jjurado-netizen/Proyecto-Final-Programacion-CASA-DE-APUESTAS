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

    for(size_t i = 0; i < caballos.size(); i++) {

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

    for(size_t i = 0; i < caballos.size(); i++) {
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

    cout << "\n�Comienza la carrera!" << endl;

    int resultado = avanzarCarrera(posiciones, avanceMin, avanceMax,
                                   caballos, meta, 1);

    cout << "\n====== RESULTADO ======" << endl;

    cout << "El ganador es: " << caballos[resultado] << endl;

    // Revisar si el jugador gano
    if(resultado == eleccion - 1) {

        int premio = apuesta * cuotas[eleccion - 1];

        cout << "�Felicidades! Ganaste " << premio << endl;

        return premio;
    }
    else {

        cout << "Tu caballo no gano la carrera." << endl;
        cout << "Perdiste la apuesta." << endl;

        return 0;
    }
}


//Funciones quedan listas para que se implementen los otros juegos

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
int jugarBlackjack(int &saldo) {

    cout << "\n========== BLACKJACK ==========" << endl;
    cout << "Saldo actual: " << saldo << endl;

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

    cout << endl;
    mostrarMano("Tus cartas", jugador, false);
    mostrarMano("Banca     ", banca, true);

    // Blackjack natural (21 con las dos primeras cartas)
    bool jugadorBJ = (puntajeMano(jugador) == 21);
    bool bancaBJ = (puntajeMano(banca) == 21);

    if(jugadorBJ || bancaBJ) {

        cout << "\nLa banca muestra sus cartas." << endl;
        mostrarMano("Banca     ", banca, false);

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

        int opcion;

        if(!(cin >> opcion)) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = 0;
        }

        if(opcion == 1) {

            jugador.push_back(mazo.back());
            mazo.pop_back();

            cout << "Sacaste: " << nombreCarta(jugador.back()) << endl;
            mostrarMano("Tus cartas", jugador, false);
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
        cout << "\nTe pasaste de 21. Perdiste la apuesta de " << apuesta << "." << endl;
        return 0;
    }

    if(puntosJugador == 21) {
        cout << "\nTienes 21, te plantas automaticamente." << endl;
    }

    // Turno automatico de la banca: pide carta hasta llegar a 17 o mas
    cout << "\n--- Turno de la banca ---" << endl;
    mostrarMano("Banca     ", banca, false);

    while(puntajeMano(banca) < 17) {

        banca.push_back(mazo.back());
        mazo.pop_back();

        cout << "La banca saca: " << nombreCarta(banca.back()) << endl;
    }

    int puntosBanca = puntajeMano(banca);

    // Determinar el ganador
    cout << "\nTu puntaje: " << puntosJugador
         << " | Banca: " << puntosBanca << endl;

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
int jugarRuleta(int &saldo) {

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

    cout << "\n========== RULETA EUROPEA ==========" << endl;
    cout << "Saldo actual: " << saldo << endl;

    mostrarTablero(tablero, rojos, -1);

    cout << "\nTipo de apuesta:" << endl;
    cout << "1. Numero especifico (0-36)" << endl;
    cout << "2. Color (rojo, negro o verde)" << endl;
    cout << "3. Par o impar" << endl;
    cout << "0. Volver" << endl;

    int tipo;

    do {
        cout << "Selecciona una opcion: ";
        tipo = leerEntero();

        if(tipo < 0 || tipo > 3) {
            cout << "Opcion no valida." << endl;
        }

    } while(tipo < 0 || tipo > 3);

    if(tipo == 0) {
        return 0;
    }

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

    // Giro aleatorio (0 a 36)
    cout << "\nLa bola gira..." << endl;

    int giro = rand() % 37;
    string colorGiro = colorRuleta(giro, rojos);

    mostrarTablero(tablero, rojos, giro);

    cout << "\nSalio el " << giro << " (" << colorGiro << ")" << endl;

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



int jugarDados(int &saldo, string nombre) {
    cout<<endl;

    int ancho = 45;
    string bienvenida = "Bienvenido al juego de dados   ";
    
    // Imprimir la bienvenida centrada
    int espaciosBienvenida = (ancho - bienvenida.length()) / 2;
    
    cout << string(ancho, '=') << endl;
    cout << string(espaciosBienvenida, ' ') << bienvenida << endl;
    
    // Imprimir el nombre centrado entre guiones
    string titulo = " " + nombre + " ";
    int espaciosIzquierda = (ancho - titulo.length()) / 2;
    int espaciosDerecha = ancho - titulo.length() - espaciosIzquierda;
    
    cout << string(espaciosIzquierda, '-') << titulo<< string(espaciosDerecha, '-') << endl;
    
    cout << string(ancho, '=') << endl;
    cout<<endl;

    // Dados

    vector<int> dados = {1, 2, 3, 4, 5, 6}; //caras

    int mdados[6][6];

//fila --> dado 1, columna --> dado 2
    for(int fila = 0; fila < 6; fila++){

        for(int colum = 0; colum < 6; colum++){

            mdados[fila][colum] = dados[fila] + dados[colum];
        }
    }

    //variables cuotas
    vector<int> cuotaSumas(11, 0);

    int cuotaPar = 0;
    int cuotaImpar = 0;

    int cuotaBajo = 0;
    int cuotaMedio = 0;
    int cuotaAlto = 0;

    //leer el archivo cuotas
    ifstream archivo("Datos/cuotas.txt");
    if(!archivo){
        cout<<"Error al abrir el archivo de cuotas"<<endl;
        return 0;
    }
    
    string linea;

    while(getline(archivo, linea)){
        stringstream ss(linea);
        string juego, tipo, seleccion, cuotaTexto;

        getline(ss, juego, ';');
        getline(ss, tipo, ';');
        getline(ss, seleccion, ';');
        getline(ss, cuotaTexto, ';');
        
        if(juego == "Dados"){

            int cuota = stoi(cuotaTexto);

            if(tipo == "suma"){
                
                int numero = stoi(seleccion);
                cuotaSumas[numero - 2] = cuota;
            
            }else if(tipo == "par_impar"){

                if(seleccion == "par"){
                    cuotaPar = cuota;

                }else if(seleccion == "impar"){
                    cuotaImpar = cuota;
                }

            }else if(tipo == "rango"){
                if(seleccion == "bajo"){
                    cuotaBajo = cuota;

                }else if(seleccion == "medio"){
                    cuotaMedio = cuota;

                }else if(seleccion == "alto"){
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

    char continuar;
    int opcion;

    do{
        //menu de apuestas
        cout<<"Su saldo actual es: " << saldo << endl;
        cout<<endl;
        
        do{
            cout<<"Tipos de apuestas: "<<endl;
            cout<<"1. Resultado especifico de la suma (2-12)"<<endl;
            cout<<"2. resultado de la suma: par o impar"<<endl;
            cout<<"3. Rangos de resultado de la suma"<<endl;
            cout<<"Seleccione un tipo de apuesta: ";
            opcion = leerEntero();

            if(opcion <= 0 || opcion > 3){
                cout<<"Opcion invalida, intentelo nuevamente"<<endl;
            }
            cout<<endl;
        }while(opcion <= 0 || opcion > 3);
        
        int seleccion;
        
        if(opcion == 1){
            
            do{
                cout<<"Marque la suma a la que desea apostar (2-12): ";
                seleccion = leerEntero();

                if(seleccion < 2 || seleccion > 12){
                    cout<<"Seleccion invalida, escoja un numero entre 2 y 12";
                }
                cout<<endl;
            }while(seleccion < 2 || seleccion > 12);
        
        }else if(opcion == 2){
            
            do{
                cout<<"¿Quieres apostar a par o impar?: "<<endl;
                cout<<"1. Par"<<endl;
                cout<<"2. Impar"<<endl;
                cout<<"Seleccione una opcion: ";
                seleccion = leerEntero();

                if(seleccion != 1 && seleccion != 2){
                    cout<<"Seleccion invalida, vuelva a intentarlo";
                }
                cout<<endl;
            }while(seleccion != 1 && seleccion != 2);
        
        }else if(opcion == 3){
            do{
                cout<<"¿Quieres apostar a: bajo, medio o alto?: "<<endl;
                cout<<"1. Bajo (2-5)"<<endl;
                cout<<"2. Medio (6-8)"<<endl;
                cout<<"3. Alto (9-12)"<<endl;
                cout<<"Seleccione una opcion: ";
                seleccion = leerEntero();
                
                if(seleccion != 1 && seleccion != 2 && seleccion != 3){
                    cout<<"Seleccion invalida, vuelva a intentarlo";
                }
                cout<<endl;
            }while(seleccion != 1 && seleccion != 2 && seleccion != 3);
        }
        
        //registrar el valor de la apuesta
        int apuesta;
        bool valido = false;
        
        do{
            cout<<"Ingrese el valor que desea apostar: ";
            cin >> apuesta;
            
            if(cin.fail()){
                cin.clear();
                cin.ignore(1000, '\n');
                
                valido = false;
                cout<<"Valor de apuesta invalido, intentelo nuevamente"<<endl;
            }else{
                valido = descontarSaldo(saldo, apuesta);
            }
        
        }while(!valido);
        cout<<endl;
    
        cout << "=============================================" << endl;
        cout << "             LANZAMIENTO DE DADOS" << endl;
        cout << "=============================================" << endl;
        cout<<"Los dados estan rodando..."<<endl;
        cout<<endl;
    
        int dado1 = rand() % 6 + 1;
        int dado2 = rand() % 6 + 1;

        //suma de los dados
        int suma = mdados[dado1 - 1][dado2 - 1];

        //resultado de los dados
        cout << "==============================================" << endl;
        cout << "                  RESULTADO:" << endl;
        cout << "                Primer dado: " << dado1 << endl;
        cout << "               Segundo dado: " << dado2 << endl;
        cout << "         La suma de los dados es: "<< suma <<endl;
        cout << "==============================================" << endl;
        cout<<endl;

        //gano/perdio
        bool ganador = false;
        int premio = 0;
        double cuotaAplicada = 0;

        //suma especifica
        if(opcion == 1){

            if(suma == seleccion){
                ganador = true;
                cuotaAplicada = cuotaSumas[seleccion - 2];
                premio = apuesta * cuotaAplicada;
            }
        }

        //1par o 2impar
        if(opcion == 2){

            if(seleccion == 1 && suma % 2 == 0){

                ganador = true;
                cuotaAplicada = cuotaPar;
                premio = apuesta * cuotaAplicada;

            }else if(seleccion == 2 && suma % 2 != 0){

                ganador = true;
                cuotaAplicada = cuotaImpar;
                premio = apuesta * cuotaAplicada;
            }
        }
        
        //rangos
        if(opcion == 3){

            if(seleccion == 1 && suma >= 2 && suma <= 5){
                ganador = true;
                cuotaAplicada = cuotaBajo;
                premio = apuesta * cuotaAplicada;
            }else if(seleccion == 2 && suma >=6 && suma <= 8){
                ganador = true;
                cuotaAplicada = cuotaMedio;
                premio = apuesta * cuotaAplicada;
            }else if(seleccion == 3 && suma >= 9 && suma <= 12){
                ganador = true;
                cuotaAplicada = cuotaAlto;
                premio = apuesta * cuotaAplicada;
            }
        }

        //coronacion o no
        if(ganador){
            cout<<"Felicidades, has ganado"<<endl;

            cout<<"tu apuesta de "<< apuesta << " se multiplico por " << cuotaAplicada<<endl; 

            cout<<"El premio obtenido es: " << premio <<endl;

            saldo += premio;
        }else{
            cout<<"Has perdido, mejor suerte a la proxima"<<endl;
        }

        cout<<endl;

        cout<<"Tu saldo actual es: "<< saldo << endl;

        cout<<"Desea jugar otra vez? (s/n): ";
        cin>>continuar;
        cout<<endl;

    }while((continuar == 's' || continuar == 'S') && saldo > 0);

    if(saldo <= 0){
        cout<<"saldo insuficiente"<<endl;
    }else{
        cout<<"Gracias por jugar"<<endl;
    }

    return 0;
}


int jugarTragamonedas(int &saldo, string nombre) {

    cout<<endl;

    int ancho = 45;
    string bienvenida = "Bienvenido al tragamonedas";
    
    // Imprimir la bienvenida centrada
    int espaciosBienvenida = (ancho - bienvenida.length()) / 2;
    
    cout << string(ancho, '=') << endl;
    cout << string(espaciosBienvenida, ' ') << bienvenida << endl;
    
    // Imprimir el nombre centrado entre guiones
    string titulo = " " + nombre + " ";
    int espaciosIzquierda = (ancho - titulo.length()) / 2;
    int espaciosDerecha = ancho - titulo.length() - espaciosIzquierda;
    
    cout << string(espaciosIzquierda, '-') << titulo<< string(espaciosDerecha, '-') << endl;
    
    cout << string(ancho, '=') << endl;


    char continuar;
   
    vector<string> simbolos;
    vector<int> multiplicadores;
   
    ifstream archivo("Datos/simbolos.txt");
   
    if(!archivo){
        cout<<"Error al abrir el archivo";
        return 0;
    }
   
    string simbolo;
    int multiplicador;
       
    while(archivo >> simbolo >> multiplicador){


        simbolos.push_back(simbolo);
        multiplicadores.push_back(multiplicador);
    }
    archivo.close();
       
    // agregar romper
    if(simbolos.empty()){
        cout<<"No hay simbolos disponibles";
         return 0;
    }
    cout<<endl;


   
    do{
       
        int apuesta;
        bool valido = false;
        int premiototal = 0;
       
        do{
   
            cout<<"Su saldo actual es: "<<saldo<<endl;
            cout<<"cuanto desea apostar: ";
            cin>>apuesta;
           
            if(cin.fail()){
                cin.clear();
                cin.ignore(1000, '\n');
                valido = false;
                cout<<"Valor de apuesta invalido, intentelo nuevamente"<<endl;
            }else{
                valido = descontarSaldo(saldo, apuesta);
            }
       
        }while(!valido);
       
        cout<<endl;


        //matriz 3 x 3 y aleatoriedad
        string maquina[3][3];
       
        for(int fila = 0; fila < 3; fila++){
           
            for(int colum = 0; colum < 3; colum++){
               
                int posicion = rand() % simbolos.size();


                maquina[fila][colum] = simbolos[posicion];
            }
        }


        //verificacion ganar/perder
       
        bool ganador = false;
        bool posicionesganadoras[3][3] = {false};
        vector<string> resultados;
       
        for(int fila = 0; fila < 3; fila++){


            if(maquina[fila][0] == maquina[fila][1] && maquina[fila][0] == maquina[fila][2]){
                resultados.push_back("Ganaste horizontalmente en la fila " + to_string(fila + 1));
               
                ganador = true;
                posicionesganadoras[fila][0] = true;
                posicionesganadoras[fila][1] = true;
                posicionesganadoras[fila][2] = true;


                string simbologanador = maquina[fila][0];


                for(size_t i = 0; i < simbolos.size(); i++){
                   
                    if(simbolos[i] == simbologanador){
                   
                        int premio = apuesta * multiplicadores[i];
                        premiototal += premio;


                        resultados.push_back(
                            "Tu apuesta de " + to_string(apuesta) +
                            " se multiplico por " + to_string(multiplicadores[i]) + "\n" +
                            "el premio obtenido es: " + to_string(premio)
                        );
                    }
                }
            }
            
        }
       
        for(int colum = 0; colum < 3; colum++){
            if(maquina[0][colum] == maquina[1][colum] && maquina[0][colum] == maquina[2][colum]){
                resultados.push_back("Ganaste verticalmente en la columna " + to_string(colum + 1));
               
                ganador = true;
                posicionesganadoras[0][colum] = true;
                posicionesganadoras[1][colum] = true;
                posicionesganadoras[2][colum] = true;
               
                string simbologanador = maquina[0][colum];


                for(size_t i = 0; i < simbolos.size(); i++){


                    if(simbolos[i] == simbologanador){
                       
                        int premio = apuesta * multiplicadores[i];
                        premiototal += premio;
                       
                        resultados.push_back(
                            "Tu apuesta de " + to_string(apuesta) +
                            " se multiplico por " + to_string(multiplicadores[i]) + "\n" +
                            "el premio obtenido es: " + to_string(premio)
                        );
                    }
                }
            }
        }


        //cout<<endl;
   
        if(maquina[1][1] == maquina[0][0] && maquina[1][1] == maquina[2][2] ){
            resultados.push_back("Ganaste en la diagonal principal");


            ganador = true;
            posicionesganadoras[1][1] = true;
            posicionesganadoras[0][0] = true;
            posicionesganadoras[2][2] = true;


            string simbologanador = maquina[1][1];
       
            for(size_t i = 0; i < simbolos.size(); i++){
                if(simbolos[i] == simbologanador){
               
                    int premio = apuesta * multiplicadores[i];
                    premiototal += premio;


                    resultados.push_back(
                        "Tu apuesta de " + to_string(apuesta) +
                        " se multiplico por " + to_string(multiplicadores[i]) + "\n" +
                        "el premio obtenido es: " + to_string(premio)
                    );
                }
            }
        }
        //cout<<endl;
       
        if(maquina[1][1] == maquina[2][0] && maquina[1][1] == maquina[0][2]){
            resultados.push_back("Ganaste en la diagonal secundaria");
           
            ganador = true;
            posicionesganadoras[1][1] = true;
            posicionesganadoras[2][0] = true;
            posicionesganadoras[0][2] = true;
           
            string simbologanador = maquina[1][1];
           
            for(size_t i = 0; i < simbolos.size(); i++){
           
                if(simbolos[i] == simbologanador){
               
                    int premio = apuesta * multiplicadores[i];
                    premiototal += premio;
               
                    resultados.push_back(
                        "Tu apuesta de " + to_string(apuesta) +
                        " se multiplico por " + to_string(multiplicadores[i]) + "\n" +
                        "el premio obtenido es: " + to_string(premio)
                    );
                }
            }
        }


        //mostrar el traga
        cout<<"\n================ TRAGAMONEDAS ================\n";


        for(int fila = 0; fila < 3; fila++){
            cout<<"+--------------+--------------+--------------+"<<endl;
           
            for(int colum = 0; colum < 3; colum++){


                string contenido = maquina[fila][colum];


                if(posicionesganadoras[fila][colum]){
                    contenido = "*" + contenido + "*";
                }
                cout<< "| " << left << setw(12) << contenido<<" ";
            }
            cout<<endl;
        }
        cout<<"+--------------+--------------+--------------+"<<endl;
        cout<<endl;


        for(size_t i = 0; i < resultados.size(); i++){
            cout<< resultados[i] <<endl;
        }
       
        if(ganador == false){
            cout<<"Perdiste, mejor suerte a la proxima"<<endl;
        }else{
            cout<<endl;
            cout<<"¡¡Excelente victoria, si ganaste una vez puedes ganar otra!!"<<endl;
        }
        cout<<endl;
       
        saldo += premiototal;
        cout<<"El total del premio es de: "<<premiototal<<endl;
        cout<<"Su saldo final es: "<<saldo<<endl;


        cout<<endl;


        cout<<"Desea jugar otra vez? (s/n): ";
        cin>>continuar;


    }while((continuar == 's' || continuar == 'S') && saldo > 0);
    cout<<endl;


    if(saldo <= 0){
        cout<<"saldo insuficiente"<<endl;
    }else{
        cout<<"Gracias por jugar"<<endl;
    }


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
                                premio = jugarDados(saldos[i], nombres[i]);
                                break;

                            case 5:
                                premio = jugarTragamonedas(saldos[i], nombres[i]);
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

                    cout << "\n�Tenemos un ganador!" << endl;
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
