/** @file Sistema.hh
    @brief Especificación de la clase Sistema
*/

#ifndef _SISTEMA_
#define _SISTEMA_

#include "Estacion.hh"
#include "Bicicleta.hh"

#ifndef NO_DIAGRAM
#include <iostream>
#include <string>
#include <map>
#include "BinTree.hh"
#endif

using namespace std;

/*
 * Clase Sistema
 */

/** @class Sistema
    @brief Representa las características y operaciones del sistema de Bicing */

class Sistema {

private:
    /** @brief Estructura del sistema de estaciones */
    BinTree<string> estructura;

    /** @brief Todas las estaciones del sistema */
    map<string, Estacion> estaciones;

    /** @brief Todas las bicicletas del sistema */
    map<string, Bicicleta> todas_bicis;

    /** @brief Capacidad total del sistema */
    int plazas_totales;

    /** @brief Número de bicicletas/plazas ocupadas del sistema */
    int num_bicis;

    /** @brief Todas las plazas libres del sistema */
    int libres;

    /** @brief Cambio de bicicletas de dos estaciones de origen a una de destino, pero sin contarlo como viaje
      \pre Las estaciones de origen y de destino no son vacías.
           Left, Right >= 0.
           A_mover >= 0.
      \post Se han movido las bicicletas de las estaciones de origen a la de destino, pero sin contarlo como viajes.
    */
    void mover_bicis_sin_viaje(Estacion& origen_l, Estacion& origen_r, Estacion& destino, int& a_mover, int& left, int& right);

    /** @brief Operación de reestructuración de bicicletas
      \pre El árbol no es vacío.
           El map de estaciones no es vacío.
      \post Se han movido las bicicletas siguiendo los criterios explicados en subir_bicis.
    */
    void reestructurar_ubicacion(const BinTree<string>& arbol, map<string, Estacion>& map_est);

    /** @brief Operación de lectura del sistema
      \pre El árbol no es vacío.
           El map de estaciones no es vacío.
      \post El árbol contiene la estructura de las estaciones.
            El map contiene las estaciones ordenadas y sus características
    */
    void inmersion_leer(BinTree<string>& arbol, map<string, Estacion>& map_est);

    /** @brief Asignación de la estación según el coeficiente de desocupación.
     *         Coeficiente = (plazas libres/número de estaciones) desde esa estación incluida hasta abajo
      \pre El árbol no es vacío.
           El map de estaciones no es vacío.
      \post En id_max se ha guardado el identificador (más pequeño) de la estación con el menor coeficiente de desocupación.
    */
    void calcular_coeficientes(const BinTree<string>& arbol, const map<string, Estacion>& map_est, double& num_estaciones, double& plazas, double& max, string& id_max);

public:
    //constructoras

    /** @brief Constructora
      \pre Cierto
      \post Crea un sistema vacío.
    */
    Sistema();

    //lectura
    
    /** @brief Operación de lectura del sistema
      \pre Cierto
      \post El sistema contiene la estructura de estaciones y la capacidad.
    */
    void leer_sistema();

    //comandos

    /** @brief Adición de una bicicleta al sistema
      \pre El identificador de la bicicleta es válido (solo números y letras)
           El identificador de la estación es válido (solo números y letras)
      \post Ya existe bici, no existe estación, no cabe bici -> error
            Si no hay error, se añade la bici a la estación
    */
    void alta_bici(const string& id_bici, const string& id_estacion);

    /** @brief Eliminación de una bicicleta del sistema
      \pre El identificador de la bicicleta es válido (solo números y letras)
      \post No existe bici -> error
            Si no hay error, la bici queda eliminada del sistema
    */
    void baja_bici(const string& id_bici);
    
    /** @brief Operación de escritura de la estación de una bicicleta
      \pre El identificador de la bicicleta es válido (solo números y letras)
      \post No existe bici -> error
            Si no hay error, se imprime el identificador de la estación
            en la que está la bici
    */
    void estacion_bici(const string& id_bici);
    
    /** @brief Operación de escritura de los viajes de una bicicleta
      \pre El identificador de la bicicleta es válido (solo números y letras)
      \post No existe bici -> error
            Si no hay error, se imprimen los viajes de la bici en el orden
            en el que los ha hecho
    */
    void viajes_bici(const string& id_bici);
    
    /** @brief Cambio de una bicicleta de una estación a otra
      \pre El identificador de la bicicleta es válido (solo números y letras)
           El identificador de la estación de destino es válido
           (solo números y letras)
      \post No existe bici, no existe destino, origen = destino, no cabe -> error.
            Si no hay error, a la bici se le añade un viaje y pasa a estar
            en la estación de destino
    */
    void mover_bici(const string& id_bici, const string& destino);
    
    /** @brief Operación de escritura de bicicletas de una estación
      \pre El identificador de la estación es válido (solo números y letras)
      \post No existe estación -> error
            Si no hay error, escribe las bicis que hay en dicha estación
            en orden de identificador
    */
    void bicis_estacion(const string& id_estacion);
    
    /** @brief Modificadora de la capacidad de una estación
      \pre El identificador de la estación es válido (solo números y letras)
           n es un entero positivo (n > 0)
      \post No existe estación, n < plazas ocupadas en la estación -> error
            Si no hay error, la capacidad de la estación se ha cambiado a n
    */
    void modificar_capacidad(const string& id_estacion, const int& n);
    
    /** @brief Operación de escritura de plazas libres totales
      \pre Cierto
      \post Imprime cuántas plazas libres hay en todo el sistema
    */
    void plazas_libres() const;
    
    /** @brief Operación de reestructuración de bicicletas
      \pre Cierto
      \post Acerca las bicis hacia la primera estación siguiendo unos criterios:
            Se suben las bicicletas de las dos estaciones siguientes hacia la estación
            en la que estoy. Intento rellenarla de la manera más equilibrada posible.
            Si queda una bicicleta por subir y las dos estaciones tienen la misma cantidad
            de bicicletas, se escoge la que tenga el menor identificador.
            Solo se puede pasar a las siguientes estaciones si ya se ha movido la de arriba.
    */
    void subir_bicis();
    
    /** @brief Asignación de una estación a una bicicleta
      \pre El identificador de la bicicleta es válido (solo números y letras)
      \post Ya existe bici, no cabe -> error
            Si no hay error, a la bici se le asigna una estación siguiendo
            unos criterios y se imprime dicha estación.
            Criterios: Se escoge la estación que tenga mayor coeficiente de desocupación.
            Coeficiente: número total de plazas libres / número de estaciones. Desde la estación
            en la que estoy (incluida) hacia abajo.
            Si hay empate, se escoge la que tenga el menor identificador
    */
    void asignar_estacion(const string& id_bici);
};
#endif
