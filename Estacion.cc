/** @file Estacion.cc
    @brief Código de la clase Estacion 
*/

#include "Estacion.hh"


    //constructoras

Estacion::Estacion() {
    identificador = "incorrecto";
    capacidad = -1;
    ocupadas = -1;
    libres = -1;
}

Estacion::Estacion(const string& id_estacion) {
    identificador = id_estacion;
    capacidad = 1;
    ocupadas = 0;
    libres = 1;
}

Estacion::Estacion(const string& id_estacion, const int& cap) {
    identificador = id_estacion;
    capacidad = cap;
    ocupadas = 0;
    libres = cap;
}

    //consultoras

string Estacion::consultar_id() const {
    return identificador;
}

int Estacion::consultar_capacidad() const {
    return capacidad;
}

int Estacion::cuantas_bicis() const {
    return ocupadas;
}

int Estacion::plazas_libres() const {
    return libres;
}

map<string,Bicicleta>::iterator Estacion::primera_bici() {
    return bicicletas.begin();
}

    //modificadoras
    
void Estacion::modificar_capacidad(const int& n) {
    int diferencia = n - capacidad;
    capacidad = n;
    libres += diferencia;
}

void Estacion::cambiar_bici(const string& id_bici, Bicicleta& bici) {
    bici.mover_bici(identificador);
    bicicletas[id_bici] = bici;
    ++ocupadas;
    --libres;
}

void Estacion::cambiar_bici_sin_viaje(const string& id_bici, Bicicleta& bici) {
    bici.mover_no_viaje(identificador);
    bicicletas[id_bici] = bici;
    ++ocupadas;
    --libres;
}

void Estacion::nueva_bici(const string& id_bici) {
    bicicletas[id_bici] = Bicicleta(id_bici, identificador);
    ++ocupadas;
    --libres;
}
    

void Estacion::borrar_bici(const string& id_bici) {
    bicicletas.erase(id_bici);
    --ocupadas;
    ++libres;
}

    //escritura

void Estacion::escribir_bicis() const {
    map<string, Bicicleta>::const_iterator it = bicicletas.begin();
    while (it != bicicletas.end()) {
        cout << it->first << endl;
        ++it;
    }
}
