/** @file Sistema.cc
    @brief Código de la clase Sistema 
*/

#include "Sistema.hh"

using namespace std;

void Sistema::mover_bicis_sin_viaje(Estacion& origen_l, Estacion& origen_r, Estacion& destino, int& a_mover, int& bicis_left, int& bicis_right) {
    map<string, Bicicleta>::iterator it_bici;
    //bucle 1
    while (a_mover > 0 and bicis_left > bicis_right) { //voy moviendo hasta que se iguala con bicis_right
        it_bici = origen_l.primera_bici();
        string id_bici = it_bici->first;
        it_bici = todas_bicis.find(id_bici);
        destino.cambiar_bici_sin_viaje(id_bici, it_bici->second);
        origen_l.borrar_bici(id_bici);
        --a_mover;
        --bicis_left;
    }
    //bucle 2
    while (a_mover > 0 and bicis_right > bicis_left) { //voy moviendo hasta que se iguala con bicis_left
        it_bici = origen_r.primera_bici();
        string id_bici = it_bici->first;
        it_bici = todas_bicis.find(id_bici);
        destino.cambiar_bici_sin_viaje(id_bici, it_bici->second);
        origen_r.borrar_bici(id_bici);
        --a_mover;
        --bicis_right;
    }
    //muevo la misma cantidad de un lado y del otro
    //si queda 1 bici por mover y el número de bicis en ambos lados es igual, elijo la bici con menor id
    if (a_mover%2 == 0) { //huecos pares, no hay que elegir
        //bucle 3
        while (a_mover > 0) { //muevo todas de un lado al otro
            it_bici = origen_l.primera_bici();
            string id_bici = it_bici->first;
            it_bici = todas_bicis.find(id_bici);
            destino.cambiar_bici_sin_viaje(id_bici, it_bici->second);
            origen_l.borrar_bici(id_bici);
            --a_mover;
            --bicis_left;
            it_bici = origen_r.primera_bici();
            id_bici = it_bici->first;
            it_bici = todas_bicis.find(id_bici);
            destino.cambiar_bici_sin_viaje(id_bici, it_bici->second);
            origen_r.borrar_bici(id_bici);
            --a_mover;
            --bicis_right;
        }
    }
    else { //huecos impares, habrá que desempatar
        //bucle 4
        while (a_mover > 1) { //muevo todas de un lado a otro hasta que queda 1
            it_bici = origen_l.primera_bici();
            string id_bici = it_bici->first;
            it_bici = todas_bicis.find(id_bici);
            destino.cambiar_bici_sin_viaje(id_bici, it_bici->second);
            origen_l.borrar_bici(id_bici);
            --a_mover;
            --bicis_left;
            it_bici = origen_r.primera_bici();
            id_bici = it_bici->first;
            it_bici = todas_bicis.find(id_bici);
            destino.cambiar_bici_sin_viaje(id_bici, it_bici->second);
            origen_r.borrar_bici(id_bici);
            --a_mover;
            --bicis_right;
        }
        //cuando queda 1, eliges el de id menor
        if (origen_l.primera_bici()->first < origen_r.primera_bici()->first) {
            //id izquierda menor, paso la bici de la izquierda
            it_bici = origen_l.primera_bici();
            string id_bici = it_bici->first;
            it_bici = todas_bicis.find(id_bici);
            destino.cambiar_bici_sin_viaje(id_bici, it_bici->second);
            origen_l.borrar_bici(id_bici);
            --a_mover;
            --bicis_left;
        }
        else {
            //paso la bici de la derecha
            it_bici = origen_r.primera_bici();
            string id_bici = it_bici->first;
            it_bici = todas_bicis.find(id_bici);
            destino.cambiar_bici_sin_viaje(id_bici, it_bici->second);
            origen_r.borrar_bici(id_bici);
            --a_mover;
            --bicis_right;
        }
    }
}

void Sistema::reestructurar_ubicacion(const BinTree<string>& arbol, map<string, Estacion>& map_est) {
    if (not arbol.left().empty()) {
        //con que mire solo el árbol izquierdo
        //ya sé que el derecho no será vacío tampoco (o sí)
        string id_left = arbol.left().value();
        string id_right = arbol.right().value();
        int bicis_a_mover; //cuántas bicis voy a mover. ahora mismo quiero que tenga TODAS las bicis de ambas estaciones
        map<string, Estacion>::iterator it_left = map_est.find(id_left);
        int bicis_left = it_left->second.cuantas_bicis(); //total bicis del izquierdo
        map<string, Estacion>::iterator it_right = map_est.find(id_right);
        int bicis_right = it_right->second.cuantas_bicis(); //total bicis del derecho
        bicis_a_mover = bicis_left + bicis_right;
        map<string, Estacion>::iterator it_estacion = map_est.find(arbol.value());
        int espacio_libre = it_estacion->second.plazas_libres(); //guardo las plazas libres de la estación del nodo
        if (bicis_a_mover > espacio_libre) {
            bicis_a_mover = espacio_libre;
        }
        mover_bicis_sin_viaje(it_left->second, it_right->second, it_estacion->second, bicis_a_mover, bicis_left, bicis_right);
        reestructurar_ubicacion(arbol.left(), map_est);
        reestructurar_ubicacion(arbol.right(), map_est);
    }
}

void Sistema::inmersion_leer(BinTree<string>& arbol, map<string, Estacion>& map) {
    string id;
    cin >> id;
    if (id != "#") {
        int capacidad;
        cin >> capacidad;
        if (capacidad >= 1) {
            plazas_totales += capacidad;
            map[id] = Estacion(id, capacidad);
        }
        else {
            plazas_totales += 1;
            map[id] = Estacion(id);
        }
        BinTree<string> left;
        BinTree<string> right;
        inmersion_leer(left, map);
        inmersion_leer(right, map);
        arbol = BinTree<string>(id, left, right);
    }
}

void Sistema::calcular_coeficientes(const BinTree<string>& arbol, const map<string, Estacion>& map_est, double& num_estaciones, double& plazas, double& max, string& id_max) {
    if (arbol.left().empty()) { //estación hoja
        //con que mire solo el árbol izquierdo
        //ya sé que el derecho será vacío también (o no)
        string id = arbol.value();
        map<string, Estacion>::const_iterator it_est = map_est.find(id);
        num_estaciones = 1;
        plazas = it_est->second.plazas_libres();
        double coeficiente = plazas/num_estaciones;
        if ((coeficiente > max) or (coeficiente == max and id < id_max)) {
            max = coeficiente;
            id_max = id;
        }
    }
    else { //estación por el medio o primera estación
        string id = arbol.value();
        map<string, Estacion>::const_iterator it_est = map_est.find(id);
        double estaciones_left;
        double plazas_left;
        calcular_coeficientes(arbol.left(), map_est, estaciones_left, plazas_left, max, id_max);
        double estaciones_right;
        double plazas_right;
        calcular_coeficientes(arbol.right(), map_est, estaciones_right, plazas_right, max, id_max);
        plazas = plazas_left + plazas_right + it_est->second.plazas_libres();
        num_estaciones = estaciones_left + estaciones_right + 1;
        double coeficiente = plazas/num_estaciones;
        if ((coeficiente > max) or (coeficiente == max and id < id_max)) {
            max = coeficiente;
            id_max = id;
        }
    }
}

Sistema::Sistema() {
    plazas_totales = 0;
    num_bicis = 0;
    libres = 0;
}

void Sistema::leer_sistema() {
    inmersion_leer(estructura, estaciones);
    libres = plazas_totales;
}

//comandos

void Sistema::alta_bici(const string& id_bici, const string& id_estacion) {
    map<string, Bicicleta>::iterator it_bici = todas_bicis.find(id_bici);
    map<string, Estacion>::iterator it_estacion = estaciones.find(id_estacion);
    if (it_bici != todas_bicis.end()) cout << "error: la bici ya existe" << endl;
    else if (it_estacion == estaciones.end()) cout << "error: la estacion no existe" << endl;
    else if (it_estacion->second.plazas_libres() == 0) cout << "error: la bici no cabe" << endl;
    else {
        todas_bicis[id_bici] = Bicicleta(id_bici, id_estacion);
        it_estacion->second.nueva_bici(id_bici);
        ++num_bicis;
        --libres;
    }
}

void Sistema::baja_bici(const string& id_bici) {
    map<string, Bicicleta>::iterator it_bici = todas_bicis.find(id_bici);
    if (it_bici == todas_bicis.end()) cout << "error: la bici no existe" << endl;
    else {
        map<string, Estacion>::iterator it_estacion = estaciones.find(it_bici->second.donde_esta());
        it_estacion->second.borrar_bici(id_bici);
        todas_bicis.erase(it_bici);
        --num_bicis;
        ++libres;
    }
}

void Sistema::estacion_bici(const string& id_bici) {
    map<string, Bicicleta>::iterator it_bici = todas_bicis.find(id_bici);
    if (it_bici == todas_bicis.end()) cout << "error: la bici no existe" << endl;
    else cout << it_bici->second.donde_esta() << endl;
}

void Sistema::viajes_bici(const string& id_bici) {
    map<string, Bicicleta>::iterator it_bici = todas_bicis.find(id_bici);
    if (it_bici == todas_bicis.end()) cout << "error: la bici no existe" << endl;
    else it_bici->second.que_viajes();
}

void Sistema::mover_bici(const string& id_bici, const string& destino) {
    map<string, Bicicleta>::iterator it_bici = todas_bicis.find(id_bici);
    map<string, Estacion>::iterator it_estacion = estaciones.find(destino);
    if (it_bici == todas_bicis.end()) cout << "error: la bici no existe" << endl;
    else if (it_estacion == estaciones.end()) cout << "error: la estacion no existe" << endl;
    else if (it_estacion->second.plazas_libres() == 0) cout << "error: la bici no cabe" << endl;
    else {
        string origen = it_bici->second.donde_esta();
        if (origen == destino) cout << "error: la bici ya esta en el sitio" << endl;
        else {
            it_estacion->second.cambiar_bici(id_bici, it_bici->second);
            it_estacion = estaciones.find(origen);
            it_estacion->second.borrar_bici(id_bici);
        }
    }
}

void Sistema::bicis_estacion(const string& id_estacion) {
    map<string, Estacion>::iterator it_estacion = estaciones.find(id_estacion);
    if (it_estacion == estaciones.end()) cout << "error: la estacion no existe" << endl;
    else it_estacion->second.escribir_bicis();
}

void Sistema::modificar_capacidad(const string& id_estacion, const int& n) {
    map<string, Estacion>::iterator it_estacion = estaciones.find(id_estacion);
    if (it_estacion == estaciones.end()) cout << "error: la estacion no existe" << endl;
    else if (n < it_estacion->second.cuantas_bicis()) cout << "error: capacidad insuficiente" << endl;
    else {
        int diferencia = n - it_estacion->second.consultar_capacidad(); //número al que cambio - número que ya tengo
        it_estacion->second.modificar_capacidad(n);
        plazas_totales += diferencia;
        libres += diferencia;
    }
}

void Sistema::plazas_libres() const {
    cout << libres << endl;
}

void Sistema::subir_bicis() {
    reestructurar_ubicacion(estructura, estaciones);
}

void Sistema::asignar_estacion(const string& id_bici) {
    map<string, Bicicleta>::iterator it_bici = todas_bicis.find(id_bici);
    if (it_bici != todas_bicis.end()) cout << "error: la bici ya existe" << endl;
    else if (libres == 0) cout << "error: no hay plazas libres" << endl;
    else {
        double num_estaciones;
        double plazas;
        double max = 0;
        string id_max = estaciones.rbegin()->first;
        calcular_coeficientes(estructura, estaciones, num_estaciones, plazas, max, id_max);
        alta_bici(id_bici, id_max);
        cout << id_max << endl;
    }
}
