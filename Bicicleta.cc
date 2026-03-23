/** @file Bicicleta.cc
    @brief Código de la clase Bicicleta
*/

#include <iostream>
#include "Bicicleta.hh"

Bicicleta::Bicicleta() {
    identificador = "incorrecto";
    estacion = "incorrecto";
}

Bicicleta::Bicicleta(const string& id_bici, const string& id_estacion) {
    identificador = id_bici;
    estacion = id_estacion;
}

string Bicicleta::donde_esta() const {
    return estacion;
}

void Bicicleta::mover_bici(const string& id_estacion) {
    viajes.emplace_back(estacion, id_estacion);
    estacion = id_estacion;
}

void Bicicleta::mover_no_viaje(const string& id_estacion) {
    estacion = id_estacion;
}

void Bicicleta::que_viajes() const {
    list<pair<string, string>>::const_iterator it=viajes.begin();
    while (it != viajes.end()) {
        cout << it->first << ' ' << it->second << endl;
        ++it;
    }
}
