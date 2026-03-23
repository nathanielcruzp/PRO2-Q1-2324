/** @mainpage Bicing bifurcado

    El programa principal se encuentra en el módulo program.cc.
    Atendiendo a los tipos de datos sugeridos en el enunciado, necesitaremos un
    módulo para representar el Sistema de estaciones, otro para el tipo Estación
    y otro para el tipo Bicicleta.

*/

/** @file program.cc

    @brief Programa principal
*/

#include "Sistema.hh"
#ifndef NO_DIAGRAM
#include <iostream>
#endif

using namespace std;

int main() {
    Sistema sis;
    sis.leer_sistema();
    string com;
    cin >> com;
    while (com != "fin") {
        if (com == "alta_bici" or com == "ab") {
            string id_bici;
            cin >> id_bici;
            string id_estacion;
            cin >> id_estacion;
            cout << '#' << "ab" << ' ' << id_bici << ' ' << id_estacion << endl;
            sis.alta_bici(id_bici, id_estacion);
            cin >> com;
        }
        else if (com == "baja_bici" or com == "bb") {
            string id_bici;
            cin >> id_bici;
            cout << '#' << "bb" << ' ' << id_bici << endl;
            sis.baja_bici(id_bici);
            cin >> com;
        }
        else if (com == "estacion_bici" or com == "eb") {
            string id_bici;
            cin >> id_bici;
            cout << '#' << "eb" << ' ' << id_bici << endl;
            sis.estacion_bici(id_bici);
            cin >> com;
        }
        else if (com == "viajes_bici" or com == "vb") {
            string id_bici;
            cin >> id_bici;
            cout << '#' << "vb" << ' ' << id_bici << endl;
            sis.viajes_bici(id_bici);
            cin >> com;
        }
        else if (com == "mover_bici" or com == "mb") {
            string id_bici;
            cin >> id_bici;
            string id_estacion;
            cin >> id_estacion;
            cout << '#' << "mb" << ' ' << id_bici << ' ' << id_estacion << endl;
            sis.mover_bici(id_bici, id_estacion);
            cin >> com;
        }
        else if (com == "bicis_estacion" or com == "be") {
            string id_estacion;
            cin >> id_estacion;
            cout << '#' << "be" << ' ' << id_estacion << endl;
            sis.bicis_estacion(id_estacion);
            cin >> com;
        }
        else if (com == "modificar_capacidad" or com == "mc") {
            string id_estacion;
            cin >> id_estacion;
            int n;
            cin >> n;
            cout << '#' << "mc" << ' ' << id_estacion << ' ' << n << endl;
            sis.modificar_capacidad(id_estacion, n);
            cin >> com;
        }
        else if (com == "plazas_libres" or com == "pl") {
            cout << '#' << "pl" << endl;
            sis.plazas_libres();
            cin >> com;
        }
        else if (com == "subir_bicis" or com == "sb") {
            cout << '#' << "sb" << endl;
            sis.subir_bicis();
            cin >> com;
        }
        else if (com == "asignar_estacion" or com == "ae") {
            string id_bici;
            cin >> id_bici;
            cout << '#' << "ae" << ' ' << id_bici << endl;
            sis.asignar_estacion(id_bici);
            cin >> com;
        }
    }
}
