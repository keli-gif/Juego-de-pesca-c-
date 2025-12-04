#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <memory>
using namespace std;

// ----- MARISCOS -------

//Clase Mariscos (Padre)
class Mariscos {
protected:
    string tipoEspecie; //Cual es la especie (pez, molusco o crustaceo)
    string nombre; //El nombre del animal
    double peso; // El peso del animal, que es aleatorio
    double precio; //El precio por kilo
public:
    //Constructor
    Mariscos(string especie, string nombre, double minPeso, double maxPeso, double precioKilo)
        : tipoEspecie(especie), nombre(nombre)
    {
        // Peso aleatorio en un rango
        double aleatorio = (double)rand() / RAND_MAX; //Genera un número
        peso = minPeso + aleatorio * (maxPeso - minPeso); //Calculo el peso de manera aleatoria, segun el rango establecido del Marisco

        // Precio según el peso
        precio = precioKilo * peso;
    }

    double getPeso() { return peso; } //Devolver peso
    double getPrecio() { return precio; } //Devolver precio
    string getNombreDelMariscos() {return nombre;} //Devolver nombre

    // Información de lo pescado
    virtual void mostrarInfoPesca() const{
        cout << "Especie: " << tipoEspecie << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Peso: " << peso << " kg" << endl;
        cout << "Precio: $" << precio << endl;
    }
    virtual ~Mariscos(){} //Metodo destructor
};

// Clase de cada marisco con sus datos (hijas)
class Pulpo : public Mariscos {
public:
    Pulpo() : Mariscos("Molusco","Pulpo",1,5,90) {} // Especie: molusco , Nombre : pulpo, Peso: entre 1 y 5 kilos, PrecioKilo: $90
};

class Mojarra : public Mariscos {
public:
    Mojarra() : Mariscos("Pez","Mojarra",0.35,0.9,60) {} // Especie: pez , Nombre : mojarra, Peso: entre 0.35 y 0.9 kilos, PrecioKilo: $60
};

class Carpa : public Mariscos {
public:
    Carpa() : Mariscos("Pez","Carpa",1.5,3,70) {} // Especie: pez , Nombre : Carpa, Peso: entre 1.5 y 3 kilos, PrecioKilo: $70
};

class Bagre : public Mariscos {
public:
    Bagre() : Mariscos("Pez","Bagre",3,8,60) {} // Especie: pez , Nombre : bagre, Peso: entre 3 y 8 kilos, PrecioKilo: $60
};

class Camaron : public Mariscos {
public:
    Camaron() : Mariscos("Crustaceo","Camaron",0.04,0.06,180) {} // Especie: crustaceo , Nombre : camaron, Peso: entre 0.04 y 0.06 kilos, PrecioKilo: $180
};

class Langosta : public Mariscos {
public:
    Langosta() : Mariscos("Crustaceo","Langosta",1.5,5,550) {} // Especie: crustaceo , Nombre : langosta, Peso: entre 1.5 y 5 kilos, PrecioKilo: $550
};

class PezGlobo : public Mariscos {
public:
    PezGlobo() : Mariscos("Pez","PezGlobo",1,6,0) {} // Especie: pez , Nombre : pez globo, Peso: entre 1 y 6 kilos, PrecioKilo: pez venenoso (No lo puedes vender)
    void mostrarInfoPesca() const override{
        Mariscos :: mostrarInfoPesca ();
        cout << "Este pez es venenoso. No lo se puede vender x_x" << endl;
    }
};

//Los mariscos aparecen de forma aleatoria, con diferentes porcentajes de probalilidad
Mariscos* pescar() {
    int random = rand() % 100;
    if (random <= 20) return new Mojarra();   // 21% de probailidad
    else if (random <= 40) return new Carpa();// 20% de probailidad
    else if (random <= 60) return new Bagre();// 20% de probailidad
    else if (random <= 80) return new Camaron();// 20% de probailidad
    else if (random <= 90) return new PezGlobo();// 10% de probailidad
    else if (random <= 96) return new Pulpo();// 6% de probailidad
    else return new Langosta();// 3% de probailidad
}

// ----- BARCOS Y REDES -------

// Clase red (padre).
class Red {
    int mantenimiento; //Resistencia de la red, que es maximo 10 tiros
public:
    Red (int m = 10): mantenimiento(m){} //Metodo constructor
    void usar() { if (mantenimiento > 0) mantenimiento--; } //Mantenimiento - 1 cuando pescas
    int getMantenimiento() const { return mantenimiento;} //Devuelve resistencia
    void reparar () { mantenimiento = 10; } //Devuelve resistencia al maximo
};
// clase Barco (Padre)
class Barco {
protected:
    string nombre; //Nombre del barco
    int numTripulantes; //Numero de tripulantes
    double cargaMaxima; //Peso maximo que puede cargar el barco
    int numTiros; //Numero de tiros que puede hacer el barco
    int precio; //Precio del barco
    Red red; //Aquí hay composición, pq si el barco se rompe la red desaparece
public:
    // Metodo constructor
    Barco(string nombre, int tripulacion, double carga, int tiros, int precio)
        : nombre(nombre),numTripulantes(tripulacion),cargaMaxima(carga),numTiros(tiros),precio(precio),red(10){}

    //Obtener los darotos pedidos
    string getNombre() {return nombre;}
    int getNumTiros () {return numTiros;}
    double getCargaMaxima() {return cargaMaxima;}
    int getPrecio() {return precio;}

    // Resistencia de la red
    int getResistenciaRed() const {
        return red.getMantenimiento();
    }

    //Mostrar información de los barcos
    void mostrarInfoBarco() {
        cout << "Nombre: " << nombre << endl;
        cout << "Numero de tripulantes: " << numTripulantes << endl;
        cout << "Carga maxima: " << cargaMaxima << " kg" << endl;
        cout << "Numero de tiros de la caña de pescar: " << numTiros << endl;
        cout << "Precio: $" << precio << endl;
        cout << "Tu red resistirá " << red.getMantenimiento()<<endl;
    }
    void usoDeRed(){red.usar();} //Llama la funsion de uso de red
    void repararRed(){red.reparar();} //Llama a la funsion para reparar la red
};

// Tipo de barcos (hijas)
class Balsa : public Barco {
public:
    Balsa() : Barco("Balsa",1,20,5,0) {} //Nombre: Balsa, #tripulantes: 1, carga: 20kg, tiros: 5, precio=$0
};

class LanchaDeMadera : public Barco {
public:
    LanchaDeMadera() : Barco("LanchaDeMadera",2,45,7,5000) {} //Nombre: Lancha de madera, #tripulantes: 2, carga: 45kg, tiros: 7, precio=$5000
};

class LanchaDeMotor : public Barco {
public:
    LanchaDeMotor() : Barco("LanchaDeMotor",3,70,10,15000) {} //Nombre: Lancha de motor, #tripulantes: 3, carga: 70kg, tiros: 10, precio=$15000
};

class BarcoGrande : public Barco {
public:
    BarcoGrande() : Barco("BarcoGrande",4,120,20,100000) {} //Nombre: Barco grande, #tripulantes: 4, carga: 120kg, tiros: 20, precio=$100000
};

class Flota : public Barco {
public:
    Flota() : Barco("Flota",5,200,50,1000000) {} //Nombre: Flota, #tripulantes: 5, carga: 200kg, tiros: 50, precio=$1000000
};

// ----- Tripulación -------
//Clase tripulación
class Tripulacion {
protected:
    string nombre; //Rango del tripulante
    double precioContratacion; //Costo para contratarlo
    int numTiros;//Tiros que hace cada tripulante
public:
    //constructor
    Tripulacion (string nombre, double precio, int tiros)
        : nombre(nombre),precioContratacion(precio), numTiros(tiros){}

    // Obtener información de tripulación
    int getTiros() {return numTiros;}
    double getPrecio() {return precioContratacion;}
    string getNombre () {return nombre;}

    //Mostrar información
    void mostrarTripulantes() {
        cout << "Nombre: " << nombre << endl;
        cout << "Precio para contratarlo: $" << precioContratacion << endl;
        cout << "Numero de tiros: " << numTiros << endl;
    }
};

// Rangos y eficiencia de la tripulación (hija)
class AyudanteDePesca : public Tripulacion {
public:
    AyudanteDePesca(): Tripulacion("Ayudante de pesca", 2000,3) {}
};
class Marinero : public Tripulacion {
public:
    Marinero() : Tripulacion("Marinero", 5000,5) {}
};
class Pescador :public Tripulacion {
public:
    Pescador () : Tripulacion("Pescador principal", 10000,8) {}
};
class MaestroPescador : public Tripulacion {
public:
    MaestroPescador () : Tripulacion("Maestro Pescador", 20000,15) {}
};

// ----- Juego -------

int main() {
    // Inicializar los numeros aleatorios
    srand(time(0)); //Numeros aleatorios cada vez que se da

    // Estado del juego
    Barco* barcoActual = new Balsa();  // Inicia con la Balsa
    double dineroJugador = 0; //Dinero que tiene el jugador
    int tirosExtra = 0; // Suma por tripulación contratada
    int dia = 1;
    bool jugando = true;

    while (jugando) { //Menu
        cout << "\nDia " << dia << endl;
        cout << "Barco actual: " << barcoActual->getNombre() << endl;
        cout << "Resistencia de Red: " << barcoActual->getResistenciaRed() << "/10" << endl; // Muestra la resistencia de la red
        cout << "Tiros: " << barcoActual->getNumTiros() << endl;
        cout << "Tiros de tripulantes: " << tirosExtra << endl;
        cout << "1. Pescar" << endl;
        cout << "2. Ver mi dinero" << endl;
        cout << "3. Ir a la tiendita" << endl;
        cout << "4. Salir" << endl;
        cout << "Elige una opcion: ";
        int opcion;
        cin >> opcion;

        if (opcion == 1) {
            double pesoTotal = 0;
            double dineroDia = 0;
            int tiros = barcoActual->getNumTiros() + tirosExtra;
            bool cargaExcedida = false;

            // Usar la red una vez por día de pesca
            barcoActual->usoDeRed();
            cout << "\nTu red ahora tiene " << barcoActual->getResistenciaRed() << " puntos de resistencia." << endl;

            if (barcoActual->getResistenciaRed() <= 0) {
                cout << "Tu red se rompió. ¡Necesitas repararla o comprar una nueva antes de pescar!" << endl;
                dia++;
                continue; // Salta al siguiente día
            }
            //Bucle
            for (int i = 1; i <= tiros; i++) {
                if (cargaExcedida) break;

                cout << "\nTiro " << i << endl;
                Mariscos* mariscoActual = pescar(); // Variable cambiada a mariscoActual
                mariscoActual->mostrarInfoPesca(); // Uso de mariscoActual

                // Verificar si si hay mas carga de la que soporta el barco
                if (pesoTotal + mariscoActual->getPeso() > barcoActual->getCargaMaxima()) { // Uso de mariscoActual
                    cout << "¡Has superado la carga maxima con esta captura!" << endl;
                    cout << "El peso de " << mariscoActual->getNombreDelMariscos() << " (" << mariscoActual->getPeso() << " kg) excede el limite." << endl; // Uso de mariscoActual
                    cout << "Se devuelve la captura al mar. Ya no puedes seguir pescando este día." << endl;
                    cargaExcedida = true;
                } else {
                    // Si el peso es menor al permitido si se toma en cuenta el pez pescado
                    pesoTotal += mariscoActual->getPeso(); // Uso de mariscoActual
                    dineroDia += mariscoActual->getPrecio(); // Uso de mariscoActual
                }
            }

            dineroJugador += dineroDia; //Suma lo que ganaste en el día
            cout << "\n--- Resumen de Pesca del Dia " << dia << " ---" << endl;
            cout << "Peso total: " << pesoTotal << " kg (Max: " << barcoActual->getCargaMaxima() << " kg)" << endl;
            cout << "Ganancia: $" << dineroDia << endl;
            cout << "Dinero total: $" << dineroJugador << endl;
            cout << "--------------------------------------" << endl;
            dia++; //Siguente día

        } else if (opcion == 2) {
            cout << "Tu dinero: $" << dineroJugador << endl; //Mostrar el dinero que tienes

        } else if (opcion == 3) { //Menu de la tienda
            cout << "\nTIENDITA" << endl;
            cout << "Barcos:" << endl;
            cout << "1. Comprar Lancha de Madera ($5000)" << endl;
            cout << "2. Comprar Lancha de Motor ($15000)" << endl;
            cout << "3. Comprar Barco Grande ($100000)" << endl;
            cout << "4. Comprar Flota ($1000000)" << endl;
            cout << "" << endl;
            cout << "Tripulacion:" << endl;
            cout << "5. Contratar Ayudante de pesca ($2000)" << endl;
            cout << "6. Contratar Marinero ($5000)" << endl;
            cout << "7. Contratar Pescador principal ($10000)" << endl;
            cout << "8. Contratar Maestro Pescador ($20000)" << endl;
            cout << "" << endl;
            cout << "Mantenimiento (Resistencia de Red: " << barcoActual->getResistenciaRed() << "/10):" << endl;
            cout << "9.Reparar el barco ($1000)" << endl;
            cout << "10.Comprar una red nueva ($3000)" << endl;
            cout << "Elige una opcion: ";
            int compra;
            cin >> compra;

            if (compra == 1) {
                if (dineroJugador >= 5000) { dineroJugador -= 5000; delete barcoActual; barcoActual = new LanchaDeMadera(); cout << "Compraste Lancha de Madera.\n"; }
                else { cout << "No tienes suficiente dinero.\n"; }
            } else if (compra == 2) {
                if (dineroJugador >= 15000) { dineroJugador -= 15000; delete barcoActual; barcoActual = new LanchaDeMotor(); cout << "Compraste Lancha de Motor.\n"; }
                else { cout << "No tienes suficiente dinero.\n"; }
            } else if (compra == 3) {
                if (dineroJugador >= 100000) { dineroJugador -= 100000; delete barcoActual; barcoActual = new BarcoGrande(); cout << "Compraste Barco Grande.\n"; }
                else { cout << "No tienes suficiente dinero.\n"; }
            } else if (compra == 4) {
                if (dineroJugador >= 1000000) { dineroJugador -= 1000000; delete barcoActual; barcoActual = new Flota(); cout << "Compraste Flota.\n"; }
                else { cout << "No tienes suficiente dinero.\n"; }
            } else if (compra == 5) {
                AyudanteDePesca a; if (dineroJugador >= a.getPrecio()) { dineroJugador -= a.getPrecio(); tirosExtra += a.getTiros(); cout << "Contrataste Ayudante de pesca.\n"; } else { cout << "No tienes suficiente dinero.\n"; }
            } else if (compra == 6) {
                Marinero m; if (dineroJugador >= m.getPrecio()) { dineroJugador -= m.getPrecio(); tirosExtra += m.getTiros(); cout << "Contrataste Marinero.\n"; } else { cout << "No tienes suficiente dinero.\n"; }
            } else if (compra == 7) {
                Pescador p; if (dineroJugador >= p.getPrecio()) { dineroJugador -= p.getPrecio(); tirosExtra += p.getTiros(); cout << "Contrataste Pescador principal.\n"; } else { cout << "No tienes suficiente dinero.\n"; }
            } else if (compra == 8) {
                MaestroPescador mp; if (dineroJugador >= mp.getPrecio()) { dineroJugador -= mp.getPrecio(); tirosExtra += mp.getTiros(); cout << "Contrataste Maestro Pescador.\n"; } else { cout << "No tienes suficiente dinero.\n"; }
            } else if (compra == 9) {
                if (dineroJugador >=1000){dineroJugador -= 1000; barcoActual -> repararRed(); cout << "Le has dado mantenimiento a tu red. Resistencia al maximo (10/10)" << endl; }
                else { cout << "No tienes suficiente dinero.\n"; }
            } else if (compra == 10) {
                if (dineroJugador >=3000){dineroJugador -= 3000; barcoActual -> repararRed(); cout << "Compraste una red nueva. Resistencia al maximo (10/10)" << endl; }
                else { cout << "No tienes suficiente dinero.\n"; }
            } else {
                cout << "Opcion invalida.\n";
            }

        } else if (opcion == 4) {
            jugando = false; //Fin de bucle y termina el barco
            cout << "Adiós marinero >u<.\n";
        } else {
            cout << "Opcion invalida.\n";
        }
    }

    return 0;
}