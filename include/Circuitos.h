/************************************************************************/
/************************************************************************/
// METODOLOGÍA DE PROGRAMACIÓN
//
//
// Fichero: Circuitos.h
//
/************************************************************************/
/************************************************************************/

#ifndef CIRCUITOS
#define CIRCUITOS

#include "Circuito.h"
#include "Carreras.h"
#include <string>

using namespace std;

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
// Clase: Circuitos
// Representa una colección de objetos Circuito, permitiendo añadir,
// acceder, eliminar y ordenar los circuitos almacenados.
//
// Propiedades:
// - TAMANIO: int - Número máximo de circuitos que se pueden almacenar.
// - vector_privado: Circuito[] - Array que almacena los objetos Circuito.
// - total_utilizados: int - Número de circuitos almacenados.
//
// Métodos:
// - Circuitos(): Constructor por defecto.
// - Circuitos(Carreras sec_carreras): Constructor que recibe una
//   SecuenciaCarreras.
// - TotalUtilizados(): Devuelve el número de circuitos almacenados.
// - Capacidad(): Devuelve la capacidad máxima de la secuencia.
// - Aniade(const Circuito& nuevo): Añade un nuevo circuito a la secuencia.
// - Elemento(int pos): Devuelve el circuito en la posición especificada.
// - EliminaTodo(): Elimina todos los circuitos de la secuencia.
// - ToString(): Devuelve una representación en string de todos los
//   circuitos.
// - Ordena(): Ordena los circuitos en la secuencia utilizando el
//   algoritmo (por inserción), basado en el identificador del circuito
//   (IdCircuito).
// - EstaVacio(): Comprueba si la secuencia está vacía.
// - Elimina(int pos): Elimina el circuito en la posición especificada.
// - Inserta(const Circuito& valor, int pos): Inserta un circuito en la
//   posición especificada.
// - GetCircuitoPorId(int el_IdCircuito): Devuelve un circuito dado
//                                        su identificador.
// - PosCircuitoPorId(int el_IdCircuito): Comprueba si existe un circuito
//                                        dado su identificador,
//                                        devolviendo -1 si no,
//                                        y devolviendo la pisicion
//                                        si existe.
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////


class Circuitos {
private:
    static const int TAMANIO = 100;
    Circuito vector_privado[TAMANIO];  
    int total_utilizados;            

public:
    /***********************************************************************/
    // Constructor por defecto
    // Inicializa la secuencia de circuitos, estableciendo el número de
    // circuitos utilizados a 0.
    /***********************************************************************/
    Circuitos(void);

    /***********************************************************************/
    // Constructor que recibe una Carreras
    // Inicializa la secuencia de circuitos a partir de los datos de la
    // secuencia de carreras.
    // Parámetros:
    // - sec_carerras: Carreras - La secuencia de carreras de la que
    //   se extraerán los circuitos.
    /***********************************************************************/
    Circuitos(Carreras sec_carreras);

    /***********************************************************************/
    // Devuelve el número de circuitos actualmente almacenados.
    // Devuelve: int - Número de circuitos en la secuencia.
    /***********************************************************************/
    int TotalUtilizados(void) const;

    /***********************************************************************/
    // Devuelve la capacidad máxima de la secuencia.
    // Devuelve: int - Capacidad máxima de la secuencia.
    /***********************************************************************/
    int Capacidad(void) const;

    /***********************************************************************/
    // Añade un nuevo circuito a la secuencia.
    // Parámetros:
    // - nuevo: Circuito - El circuito a añadir a la secuencia.
    // PRE: total_utilizados < TAMANIO
    /***********************************************************************/
    void Aniade(const Circuito& nuevo);

    /***********************************************************************/
    // Elimina todos los circuitos de la secuencia, restableciendo el
    // número de circuitos utilizados a 0.
    /***********************************************************************/
    void EliminaTodo(void);

    /***********************************************************************/
    // Devuelve una representación en cadena de todos los circuitos
    // almacenados en la secuencia.
    // Devuelve: string - Representación en cadena de los circuitos.
    /***********************************************************************/
    string ToString(void) const;

    /***********************************************************************/
    // Ordena los circuitos en la secuencia (por inserción),
    // basado en el identificador del circuito (IdCircuito).
    /***********************************************************************/
    void Ordena();

    /***********************************************************************/
    // Comprueba si la secuencia está vacía.
    // Devuelve: bool - true si está vacía, false en caso contrario.
    /***********************************************************************/
    bool EstaVacio() const;

    /***********************************************************************/
    // Elimina el circuito en la posición especificada.
    // Parámetros:
    // - pos: int - Posición del circuito a eliminar (1-indexada).
    // PRE: 1 <= pos <= TotalUtilizados()
    /***********************************************************************/
    void Elimina(int pos);

    /***********************************************************************/
    // Inserta un circuito en la posición especificada.
    // Parámetros:
    // - valor: Circuito - El circuito a insertar.
    // - pos: int - Posición donde se insertará el circuito (1-indexada).
    // PRE: 1 <= pos <= TotalUtilizados() + 1
    // PRE: TotalUtilizados() < Capacidad()
    /***********************************************************************/
    void Inserta(const Circuito& valor, int pos);

    /************************************************************************/
    // Devuelve la posición de un dato Circuito, dado su IdCircuito.
    // Parámetros:
    //      el_IdCircuito, el identificador del circuito a buscar.
    // Devuelve: la posición de la participación, o -1 si no está registrada.
    int PosCircuitoPorId(int el_IdCircuito) const;

    /***********************************************************************/
    // Devuelve un circuito dado su identificador.
    // Parámetros:
    // - el_IdCircuito: int - Identificador del circuito a buscar.
    // Devuelve: Circuito - El circuito correspondiente al identificador,
    //          o un objeto "vacío" si no existe.
    /***********************************************************************/
    Circuito GetCircuitoPorId(int el_IdCircuito) const;

    /***********************************************************************/
    // Devuelve true si existe un Circuito con un Id que recibe como parámetro
    //la funcion. Si no hay Circuito con dicho Id,
    // devuelve false
    bool ExisteCircuitoPorId(int el_IdCircuito) const;

    // OPERADORES DE ACCESO

    // Accede (lectura/escritura) a un elemento de la colección dada su
    // posición.
    // Las posiciones se numeran desde 1.
    // Parámetros:
    //      pos: Posición del elemento a acceder (desde 1).
    // Devuelve:
    //      Referencia al elemento en la posición indicada.
    Circuito& operator[](int pos);

    // Versión constante del operador [].
    const Circuito & operator[](int pos) const;

    // Accede (lectura/escritura) a un elemento de la colección dada su
    // posición.
    // Las posiciones se numeran desde 1.
    // Parámetros:
    //      pos: Posición del elemento a acceder (desde 1).
    // Devuelve:
    //      Referencia al elemento en la posición indicada.
    Circuito & operator()(int pos);

    // Versión constante del operador ().
    const Circuito & operator()(int pos) const;

    // OPERADORES LÓGICOS

    // Compara si dos objetos Circuitos son iguales.
    // Dos objetos Circuitos son iguales si contienen el mismo número de
    // objetos y
    // con los mismos IdCircuito (sin importar el orden).
    // Parámetros:
    //      otro: Otro objeto Circuitos para comparar.
    // Devuelve:
    //      true si son iguales, false en caso contrario.
    bool operator==(const Circuitos& otro) const;

    // Compara si dos objetos Circuitos son diferentes.
    // Parámetros:
    //      otro: Otro objeto Circuitos para comparar.
    // Devuelve:
    //      true si son diferentes, false en caso contrario.
    bool operator!=(const Circuitos& otro) const;

    // Compara si el primer objeto Circuitos tiene más elementos que el
    // segundo.
    // Parámetros:
    //      otro: Otro objeto Circuitos para comparar.
    // Devuelve:
    //      true si el primero tiene más elementos, false en caso contrario.
    bool operator>(const Circuitos& otro) const;

    // Compara si el primer objeto Circuitos tiene más o igual elementos que
    // el segundo.
    // Parámetros:
    //      otro: Otro objeto Circuitos para comparar.
    // Devuelve:
    //      true si el primero tiene más o igual elementos, false en caso
    // contrario.
    bool operator>=(const Circuitos& otro) const;

    // Compara si el primer objeto Circuitos tiene menos elementos que el
    // segundo.
    // Parámetros:
    //      otro: Otro objeto Circuitos para comparar.
    // Devuelve:
    //      true si el primero tiene menos elementos, false en caso contrario.
    bool operator<(const Circuitos& otro) const;

    // Compara si el primer objeto Circuitos tiene menos o igual elementos
    // que el segundo.
    // Parámetros:
    //      otro: Otro objeto Circuitos para comparar.
    // Devuelve:
    //      true si el primero tiene menos o igual elementos, false en
    // caso contrario.
    bool operator<=(const Circuitos& otro) const;

    // Implementa la intersección matemática.
    // Devuelve un nuevo objeto Circuitos que contiene todos los datos
    // Circuito comunes
    // entre los dos operandos Circuitos. No modifica ningún operando.
    // Para la comparación considera únicamente el campo IdCircuito.
    // Parámetros:
    //      otro: Otro objeto Circuitos para realizar la intersección.
    // Devuelve:
    //      Un nuevo objeto Circuitos con los elementos comunes.
    Circuitos operator*(const Circuitos& otro) const;

    // OPERADORES DE INCLUSIÓN/PERTENENCIA

    // Versión 1: [Circuitos] && [Circuitos]
    // Comprueba si el primer objeto Circuitos contiene todos los datos 
    // que están 
    // en el segundo objeto Circuitos.
    // Parámetros:
    //      otro: Otro objeto Circuitos para verificar inclusión.
    // Devuelve:
    //      true si el segundo es subconjunto del primero, false en caso
    //      contrario.
    friend bool operator&&(const Circuitos & circuitos, const Circuitos & otro);

    // Versión 2: [Circuitos] && [Circuito] 
    // Comprueba si el objeto Circuitos contiene al dato Circuito.
    // Solo se compara el campo IdCircuito.
    // Parámetros:
    //      circuito: Objeto Circuito para verificar pertenencia.
    // Devuelve:
    //      true si el circuito está contenido en Circuitos, false en caso 
    // contrario.
    friend bool operator&&(const Circuitos & circuitos, const Circuito &
                           circuito);

    // Versión 3: [Circuito] && [Circuitos]
    // Comprueba si el dato Circuito está contenido en el objeto Circuitos.
    // Solo se compara el campo IdCircuito.
    // Parámetros:
    //      circuito: Objeto Circuito para verificar pertenencia.
    //      circuitos: Objeto Circuitos donde buscar.
    // Devuelve:
    //      true si el circuito está contenido en Circuitos, false en caso
    //      contrario.
    friend bool operator && (const Circuito & circuito, const Circuitos &
                            circuitos);

    // Versión 4: [Circuitos] && [int]
    // Comprueba si el objeto Circuitos contiene un dato Circuito cuyo campo
    //      IdCircuito
    // coincide con el int dado.
    // Parámetros:
    //      id: Valor entero del IdCircuito a buscar.
    // Devuelve:
    //      true si existe un circuito con ese IdCircuito, false en caso
    //      contrario.
    friend bool operator && (const Circuitos & circuitos, const int id);

    // Versión 5: [int] && [Circuitos]
    // Comprueba si el valor int dado coincide con el valor de algún
    //campo IdCircuito
    // de un dato Circuito del objeto Circuitos.
    // Parámetros:
    //      id: Valor entero del IdCircuito a buscar.
    //      circuitos: Objeto Circuitos donde buscar.
    // Devuelve:
    //      true si existe un circuito con ese IdCircuito, false en caso
    //      contrario.
    friend bool operator&&(const int id, const Circuitos & circuitos);

    // OPERADORES ARITMÉTICOS DE ADICIÓN

    // Versión 1: [Circuitos] + [Circuitos]
    // Concatena dos datos Circuitos en uno nuevo.
    // Los valores del segundo (operando de la derecha) se añaden
    // (en el mismo orden)
    // en una copia del primero. No se añadirá un objeto Circuito si su
    // IdCircuito ya existe.
    //
    // Parámetros:
    //      otro: Objeto Circuitos a concatenar.
    // Devuelve:
    //      Un nuevo objeto Circuitos con la unión de ambos.
    friend Circuitos operator + (const Circuitos & uno, const Circuitos& otro);

    // Versión 2: [Circuitos] + [Circuito]
    // Añade un dato Circuito al final de una copia del objeto Circuitos.
    // No se añadirá si su IdCircuito ya existe en la colección.
    // Parámetros:
    //      circuito: Objeto Circuito a añadir.
    // Devuelve:
    //      Un nuevo objeto Circuitos con el circuito añadido si procede.
    friend Circuitos operator + (const Circuitos & circuitos, const Circuito &
                                circuito);

    // Versión 3: [Circuito] + [Circuitos]
    // Inserta el dato Circuito al principio de una copia del objeto Circuitos.
    // No se añadirá si su IdCircuito ya existe en la colección.
    // Parámetros:
    //      circuito: Objeto Circuito a insertar.
    //      circuitos: Objeto Circuitos donde insertar.
    // Devuelve:
    //      Un nuevo objeto Circuitos con el circuito insertado si procede.
    friend Circuitos operator + (const Circuito & circuito, const Circuitos &
                                circuitos);

    // OPERADORES COMBINADOS DE ADICIÓN

    // Versión 1: [Circuitos] += [Circuitos]
    // Todos los valores del objeto explícito se añaden (en el mismo orden)
    // al objeto implícito. No se añadirá un Circuito cuando el valor de su
    // campo
    // IdCircuito ya se encuentra en el objeto implícito.
    // Parámetros:
    //      otro: Objeto Circuitos cuyos elementos se añadirán.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Circuitos& operator += (const Circuitos& otro);

    // Versión 2: [Circuitos] += [Circuito]
    // Añade un dato Circuito al final del objeto implícito.
    // No se añadirá si su IdCircuito ya existe en la colección.
    // Parámetros:
    //      circuito: Objeto Circuito a añadir.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Circuitos& operator+=(const Circuito& circuito);

    // OPERADORES ARITMÉTICOS DE ELIMINACIÓN

    // Versión 1: [Circuitos]- [Circuitos]
    // Elimina de una copia del objeto implícito los datos Circuito cuyo
    // campo clave
    // (IdCircuito) esté presente en los datos Circuito del objeto explícito.
    // Parámetros:
    //      otro: Objeto Circuitos cuyos IdCircuito servirán para eliminar.
    // Devuelve:
    //      Un nuevo objeto Circuitos con los elementos eliminados si procede.
    Circuitos operator - (const Circuitos & otro) const;

    // Versión 2: [Circuitos]- [Circuito]
    // Elimina de una copia del objeto Circuitos el dato Circuito cuyo campo
    // clave
    // (IdCircuito) sea igual al del valor incluido en el objeto Circuito.
    // Parámetros:
    //      circuito: Objeto Circuito cuyo IdCircuito servirá para eliminar.
    // Devuelve:
    //      Un nuevo objeto Circuitos con el elemento eliminado si procede.
    Circuitos operator - (const Circuito & circuito) const;

    // Versión 3: [Circuitos]- [int]
    // Elimina de una copia del objeto Circuitos el dato Circuito cuyo campo
    // clave
    // (IdCircuito) sea igual al int dado.
    // Parámetros:
    //      id: Valor entero del IdCircuito a eliminar.
    // Devuelve:
    //      Un nuevo objeto Circuitos con el elemento eliminado si procede.
    Circuitos operator - (int id) const;

    // OPERADORES COMBINADOS DE ELIMINACIÓN

    // Versión 1: [Circuitos]-= [Circuitos]
    // Elimina del objeto implícito los datos Circuito cuyo campo clave
    // (IdCircuito)
    // coincida con algún dato Circuito del objeto explícito.
    // Parámetros:
    //      otro: Objeto Circuitos cuyos IdCircuito servirán para eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Circuitos& operator -= (const Circuitos& otro);

    // Versión 2: [Circuitos]-= [Circuito]
    // Elimina del objeto implícito el dato Circuito cuyo campo clave
    // (IdCircuito)
    // sea igual al valor dado.
    // Parámetros:
    //      circuito: Objeto Circuito cuyo IdCircuito servirá para eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Circuitos& operator -= (const Circuito& circuito);

    // Versión 3: [Circuitos]-= [int]
    // Elimina del objeto implícito el dato Circuito cuyo campo clave
    // (IdCircuito)
    // sea igual al int dado.
    // Parámetros:
    //      id: Valor entero del IdCircuito a eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Circuitos& operator -= (int id);

private:
    /***********************************************************************/
    // Devuelve el circuito en la posición especificada.
    // Parámetros:
    // - pos: int - Posición del circuito a devolver (1-indexada).
    // PRE: 1 <= pos <= TotalUtilizados()
    // Devuelve: Circuito - El circuito en la posición especificada.
    Circuito & Elemento(const int pos);

    /************************************************************************/
    // Sobrecargada const
    const Circuito & Elemento(const int pos) const;
};

#endif