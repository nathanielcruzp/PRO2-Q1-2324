/** @file Estacion.hh
    @brief Especificación de la clase Estacion
*/

#ifndef _ESTACION_
#define _ESTACION_

#include "Bicicleta.hh"

#ifndef NO_DIAGRAM
#include <iostream>
#include <string>
#include <map>
#endif

using namespace std;

/*
 * Clase Estacion
 */

/** @class Estacion
    @brief Representa las características y operaciones de las estaciones y operaciones con bicicletas */

class Estacion {

private:
    /** @brief Identificador de la estación */
    string identificador;

    /** @brief Conjunto de bicicletas que contiene la estación
     *         string id bicicleta
     */
    map<string, Bicicleta> bicicletas;

    /** @brief Número de plazas totales de la estación */
    int capacidad;

    /** @brief Número de plazas ocupadas de la estación */
    int ocupadas;

    /** @brief Número de plazas libres de la estación */
    int libres;

public:

    //constructoras

    /** @brief Constructora por defecto
     *         Solo pongo este método porque si no no me deja compilar
      \pre Cierto
      \post Crea una estación no válida.
    */
    Estacion();

    /** @brief Constructora sin capacidad específica
      \pre El identificador de la estación es válido (solo números y letras).
      \post Crea una estación con capacidad 1.
    */
    Estacion(const string& id_estacion);

    /** @brief Constructora con capacidad específica
      \pre El identificador de la estación es válido (solo números y letras).
           n es un entero mayor que 1.
      \post Crea una estación con capacidad definida.
    */
    Estacion(const string& id_estacion, const int& cap);


    //consultoras

    /** @brief Consultora del identificador de la estación
      \pre Cierto
      \post Devuelve el identificador de la estación.
    */
    string consultar_id() const;
    
    /** @brief Consultora de la capacidad de la estación
      \pre Cierto
      \post Devuelve la capacidad total de la estación.
    */
    int consultar_capacidad() const;

    /** @brief Consultora de plazas ocupadas de la estación
      \pre Cierto
      \post Devuelve el número de plazas ocupadas de la estación.
    */
    int cuantas_bicis() const;
    
    /** @brief Consultora de plazas libres de la estación
      \pre Cierto
      \post Devuelve el número de plazas libres de la estación.
    */
    int plazas_libres() const;

    /** @brief Consultora de la primera bici (id más pequeño) de la estación
      \pre Cierto
      \post Devuelve el iterador a la primera bicicleta de la estación.
    */
    map<string,Bicicleta>::iterator primera_bici();


    //modificadoras
    
    /** @brief Modificación de la capacidad de la estación
      \pre n es un entero mayor que el número de plazas ocupadas.
      \post Cambia la capacidad por n.
    */
    void modificar_capacidad(const int& n);

    /** @brief Cambio de una bicicleta de una estación a otra (el p.i)
      \pre La bicicleta NO está en la estación (pero ya existe).
      \post Se ha añadido la bicicleta a la estación.
    */
    void cambiar_bici(const string& id_bici, Bicicleta& bici);

    /** @brief Cambio de una bicicleta de una estación a otra (el p.i),
     *         pero sin contarlo como viaje.
      \pre La bicicleta NO está en la estación (pero ya existe).
      \post Se ha añadido la bicicleta a la estación, pero no se cuenta
            como viaje.
    */
    void cambiar_bici_sin_viaje(const string& id_bici, Bicicleta& bici);

    /** @brief Adición de una bicicleta
      \pre La bicicleta NO existe todavía.
      \post Se ha añadido la bicicleta a la estación.
    */
    void nueva_bici(const string& id_bici);
    
    /** @brief Eliminación de una bicicleta
      \pre La bicicleta está en la estación.
      \post Se ha borrado la bicicleta de la estación.
    */
    void borrar_bici(const string& id_bici);

    //escritura

    /** @brief Operación de escritura de bicicletas
      \pre Cierto
      \post Imprime las bicicletas que tiene la estación.
    */
    void escribir_bicis() const;
};
#endif
