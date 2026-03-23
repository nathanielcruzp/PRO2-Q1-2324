/** @file Bicicleta.hh
    @brief Especificación de la clase Bicicleta
*/

#ifndef _BICICLETA_
#define _BICICLETA_

#ifndef NO_DIAGRAM
#include <iostream>
#include <list>
#endif

using namespace std;

/*
 * Clase Bicicleta
 */

/** @class Bicicleta
    @brief Representa las características de una bicicleta y operaciones que utilizan otras clases */

class Bicicleta {

private:
    /** @brief Identificador de la bicicleta */
    string identificador;

    /** @brief Estación en la que se encuentra la bicicleta
     *         Solo te dice en qué estación está, no utiliza la clase
     */
    string estacion;

    /** @brief Viajes que ha hecho la bicicleta.
     *         pair<id estación origen, id estación destino>
     *         Uso list porque no quiero que esté en orden alfabético
     */
    list<pair<string, string>> viajes;

public:

    //constructoras

    /** @brief Constructora por defecto.
     *         Solo pongo este método porque si no no me deja compilar
      \pre Cierto
      \post Crea una bicicleta no válida.
    */
    Bicicleta();

    /** @brief Constructora
      \pre El identificador de la bici es válido (solo números y letras).
           El identificador de la estación es válido (solo números y letras).
      \post Crea una bicicleta con identificador y está en la estación
    */
    Bicicleta(const string& id_bici, const string& id_estacion);

    //consultora

    /** @brief Consultora de la estación actual
      \pre Cierto
      \post Devuelve el identificador de la estación en la que está.
    */
    string donde_esta() const;

    //modificadoras

    /** @brief Cambio de la bicicleta de una estación a otra
      \pre El identificador de la estación es válido (solo números y letras).
      \post Mueve la bicicleta de una estación a otra.
    */
    void mover_bici(const string& id_estacion);

    /** @brief Cambio de una bicicleta de una estación a otra, pero no cuenta
     *         como viaje
      \pre El identificador de la estación es válido (solo números y letras).
      \post Mueve la bicicleta de una estación a otra, pero no cuenta
            como viaje.
    */
    void mover_no_viaje(const string& id_estacion);

    //escritura

    /** @brief Operación de escritura de los viajes de la bicicleta
      \pre Cierto
      \post Imprime los viajes que ha hecho la bicicleta
    */
    void que_viajes() const;
};
#endif
