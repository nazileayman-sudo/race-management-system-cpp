/************************************************************************/
/************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero: Socios.h
//
/************************************************************************/
/************************************************************************/

#ifndef SOCIOS
#define SOCIOS

#include "Socio.h"
#include <string>

using namespace std;

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
// Clase: Socios
// Representa una colección de objetos Socio, permitiendo añadir, acceder,
// eliminar y ordenar los socios almacenados.
//
// Propiedades:
// - TAMANIO: int - Número máximo de socios que se pueden almacenar.
// - vector_privado: Socio[] - Array que almacena los objetos Socio.
// - total_utilizados: int - Número de socios almacenados.
//
// Métodos:
// - Socios(): Constructor por defecto.
// - TotalUtilizados(): Devuelve el número de socios almacenados.
// - Capacidad(): Devuelve la capacidad máxima de la .
// - Aniade(const Socio& nuevo): Añade un nuevo socio a la .
// - Elemento(int pos): Devuelve el socio en la posición especificada.
// - EliminaTodo(): Elimina todos los socios de la .
// - ToString(): Devuelve una representación en string de todos los socios.
// - Ordena(): Ordena los socios en la  utilizando el algoritmo
//             (por inserción), basado en el identificador
//             del socio (IdSocio).
// - EstaVacio(): Comprueba si la  está vacía.
// - Elimina(int pos): Elimina el socio en la posición especificada.
// - Inserta(const Socio& valor, int pos): Inserta un socio en la
//   posición especificada.
// - GetSocioPorId(int el_Socio): Devuelve un socio dado
//                                        su identificador.
// - PosSocioPorId(int el_Socio): Comprueba si existe un socio
//                                        dado su identificador,
//                                        devolviendo -1 si no,
//                                        y devolviendo la pisicion
//                                        si existe.
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

class Socios {
private:
    static const int TAMANIO = 100; // Número de casillas disponibles
    Socio vector_privado[TAMANIO];  // Almacena los objetos Socio
    int total_utilizados;            // Número de casillas ocupadas

public:
    /***********************************************************************/
    // Constructor por defecto
    // Inicializa la  de socios, estableciendo el número de
    // socios utilizados a 0.
    /***********************************************************************/
    Socios(void);

    /***********************************************************************/
    // Constructor
    // Crea un objeto Socios a partir de un objeto Socio.
    // Inicializa el número de casillas ocupadas a 0.
    Socios(const Socio & socio);

    /************************************************************************/
    // Constructor para un objeto Socios a partir de la
    // información guardada en un fichero de texto "nombre"
    Socios(const string & nombre);

    /***********************************************************************/
    // Devuelve el número de socios actualmente almacenados.
    // Devuelve: int - Número de socios en la .
    /***********************************************************************/
    int Usados(void) const;

    /***********************************************************************/
    // Devuelve la capacidad máxima de la .
    // Devuelve: int - Capacidad máxima de la .
    /***********************************************************************/
    int Capacidad(void) const;

    /***********************************************************************/
    // Añade un nuevo socio a la .
    // Parámetros:
    // - nuevo: Socio - El socio a añadir a la .
    // PRE: total_utilizados < TAMANIO
    /***********************************************************************/
    void Aniade(const Socio& nuevo);

    /***********************************************************************/
    // Elimina todos los socios de la , restableciendo el
    // número de socios utilizados a 0.
    /***********************************************************************/
    void EliminaTodos(void);

    /***********************************************************************/
    // Devuelve una representación en cadena de todos los socios
    // almacenados en la .
    // Devuelve: string - Representación en cadena de los socios.
    /***********************************************************************/
    string ToString(void) const;

    /***********************************************************************/
    // Ordena los socios en la colección (por inserción),
    // basado en el identificador del socio (IdSocio).
    /***********************************************************************/
    void Ordena();

    /***********************************************************************/
    // Comprueba si la colección Socios está vacía.
    // Devuelve: bool - true si está vacía, false en caso contrario.
    /***********************************************************************/
    bool EstaVacio() const;

    /***********************************************************************/
    // Elimina el socio en la posición especificada.
    // Parámetros:
    // - pos: int - Posición del socio a eliminar (1-indexada).
    // PRE: 1 <= pos <= TotalUtilizados()
    /***********************************************************************/
    void Elimina(int pos);

    /***********************************************************************/
    // Inserta un socio en la posición especificada.
    // Parámetros:
    // - valor: Socio - El socio a insertar.
    // - pos: int - Posición donde se insertará el socio (1-indexada).
    // PRE: 1 <= pos <= TotalUtilizados() + 1
    // PRE: TotalUtilizados() < Capacidad()
    /***********************************************************************/
    void Inserta(const Socio& valor, int pos);

    /***********************************************************************/
    // Devuelve la posición de un socio dado su IdSocio.
    // Parámetros:
    // - el_IdSocio: int - Identificador del socio a buscar.
    // Devuelve: la posición del socio, o -1 si no está registrado.
    /***********************************************************************/
    int PosSocioPorId(int el_IdSocio) const;

    /***********************************************************************/
    // Devuelve un socio dado su identificador.
    // Parámetros:
    // - el_IdSocio: int - Identificador del socio a buscar.
    // Devuelve: Socio - El socio correspondiente al identificador,
    //          o un objeto "vacío" si no existe.
    /***********************************************************************/
    Socio GetSocioPorId(int el_IdSocio) const;

    /***********************************************************************/
    // Devuelve true si existe un Socio con un Id que recibe como parámetro
    //la funcion. Si no hay socio con dicho Id,
    // devuelve false
    bool ExisteSocioPorId(int el_IdSocio) const;    

    // OPERADORES DE ACCESO

    // Accede (lectura/escritura) a un elemento de la colección dada su
    // posición.
    // Las posiciones se numeran desde 1.
    // Parámetros:
    //      pos: Posición del elemento a acceder (desde 1).
    // Devuelve:
    //      Referencia al elemento en la posición indicada.
    Socio& operator[](int pos);

    // Versión constante del operador [].
    const Socio & operator[](int pos) const;

    // Accede (lectura/escritura) a un elemento de la colección dada su
    // posición.
    // Las posiciones se numeran desde 1.
    // Parámetros:
    //      pos: Posición del elemento a acceder (desde 1).
    // Devuelve:
    //      Referencia al elemento en la posición indicada.
    Socio & operator()(int pos);

    // Versión constante del operador ().
    const Socio & operator()(int pos) const;

    // OPERADORES LÓGICOS

    // Compara si dos objetos Socios son iguales.
    // Dos objetos Socios son iguales si contienen el mismo número de objetos y
    // con los mismos IdSocio (sin importar el orden).
    // Parámetros:
    //      otro: Otro objeto Socios para comparar.
    // Devuelve:
    //      true si son iguales, false en caso contrario.
    bool operator==(const Socios& otro) const;

    // Compara si dos objetos Socios son diferentes.
    // Parámetros:
    //      otro: Otro objeto Socios para comparar.
    // Devuelve:
    //      true si son diferentes, false en caso contrario.
    bool operator!=(const Socios& otro) const;

    // Compara si el primer objeto Socios tiene más elementos que el segundo.
    // Parámetros:
    //      otro: Otro objeto Socios para comparar.
    // Devuelve:
    //      true si el primero tiene más elementos, false en caso contrario.
    bool operator>(const Socios& otro) const;

    // Compara si el primer objeto Socios tiene más o igual elementos que
    // el segundo.
    // Parámetros:
    //      otro: Otro objeto Socios para comparar.
    // Devuelve:
    //      true si el primero tiene más o igual elementos, false en caso
    // contrario.
    bool operator>=(const Socios& otro) const;

    // Compara si el primer objeto Socios tiene menos elementos que el segundo.
    // Parámetros:
    //      otro: Otro objeto Socios para comparar.
    // Devuelve:
    //      true si el primero tiene menos elementos, false en caso contrario.
    bool operator<(const Socios& otro) const;

    // Compara si el primer objeto Socios tiene menos o igual elementos
    // que el segundo.
    // Parámetros:
    //      otro: Otro objeto Socios para comparar.
    // Devuelve:
    //      true si el primero tiene menos o igual elementos, false en
    // caso contrario.
    bool operator<=(const Socios& otro) const;

    // Implementa la intersección matemática.
    // Devuelve un nuevo objeto Socios que contiene todos los datos
    // Socio comunes
    // entre los dos operandos Socios. No modifica ningún operando.
    // Para la comparación considera únicamente el campo IdSocio.
    // Parámetros:
    //      otro: Otro objeto Socios para realizar la intersección.
    // Devuelve:
    //      Un nuevo objeto Socios con los elementos comunes.
    Socios operator*(const Socios& otro) const;

    // OPERADORES DE INCLUSIÓN/PERTENENCIA

    // Versión 1: [Socios] && [Socios]
    // Comprueba si el primer objeto Socios contiene todos los datos que están 
    // en el segundo objeto Socios.
    // Parámetros:
    //      otro: Otro objeto Socios para verificar inclusión.
    // Devuelve:
    //      true si el segundo es subconjunto del primero, false en caso
    //      contrario.
    friend bool operator&&(const Socios & socios, const Socios & otro);

    // Versión 2: [Socios] && [Socio] 
    // Comprueba si el objeto Socios contiene al dato Socio.
    // Solo se compara el campo IdSocio.
    // Parámetros:
    //      socio: Objeto Socio para verificar pertenencia.
    // Devuelve:
    //      true si el socio está contenido en Socios, false en caso contrario.
    friend bool operator&&(const Socios & socios, const Socio & socio);

    // Versión 3: [Socio] && [Socios]
    // Comprueba si el dato Socio está contenido en el objeto Socios.
    // Solo se compara el campo IdSocio.
    // Parámetros:
    //      socio: Objeto Socio para verificar pertenencia.
    //      socios: Objeto Socios donde buscar.
    // Devuelve:
    //      true si el socio está contenido en Socios, false en caso contrario.
    friend bool operator && (const Socio & socio, const Socios & socios);

    // Versión 4: [Socios] && [int]
    // Comprueba si el objeto Socios contiene un dato Socio cuyo campo IdSocio
    // coincide con el int dado.
    // Parámetros:
    //      id: Valor entero del IdSocio a buscar.
    // Devuelve:
    //      true si existe un socio con ese IdSocio, false en caso contrario.
    friend bool operator&&(const Socios & socios, const int id);

    // Versión 5: [int] && [Socios]
    // Comprueba si el valor int dado coincide con el valor de algún
    //campo IdSocio
    // de un dato Socio del objeto Socios.
    // Parámetros:
    //      id: Valor entero del IdSocio a buscar.
    //      socios: Objeto Socios donde buscar.
    // Devuelve:
    //      true si existe un socio con ese IdSocio, false en caso contrario.
    friend bool operator&&(const int id, const Socios & socios);

    // OPERADORES ARITMÉTICOS DE ADICIÓN

    // Versión 1: [Socios] + [Socios]
    // Concatena dos datos Socios en uno nuevo.
    // Los valores del segundo (operando de la derecha) se añaden
    // (en el mismo orden)
    // en una copia del primero. No se añadirá un objeto Socio si su IdSocio
    // ya existe.
    // Parámetros:
    //      otro: Objeto Socios a concatenar.
    // Devuelve:
    //      Un nuevo objeto Socios con la unión de ambos.
    friend Socios operator + (const Socios & uno, const Socios& otro);

    // Versión 2: [Socios] + [Socio]
    // Añade un dato Socio al final de una copia del objeto Socios.
    // No se añadirá si su IdSocio ya existe en la colección.
    // Parámetros:
    //      socio: Objeto Socio a añadir.
    // Devuelve:
    //      Un nuevo objeto Socios con el socio añadido si procede.
    friend Socios operator + (const Socios & socios, const Socio & socio);

    // Versión 3: [Socio] + [Socios]
    // Inserta el dato Socio al principio de una copia del objeto Socios.
    // No se añadirá si su IdSocio ya existe en la colección.
    // Parámetros:
    //      socio: Objeto Socio a insertar.
    //      socios: Objeto Socios donde insertar.
    // Devuelve:
    //      Un nuevo objeto Socios con el socio insertado si procede.
    friend Socios operator + (const Socio & socio, const Socios & socios);

    // OPERADORES COMBINADOS DE ADICIÓN

    // Versión 1: [Socios] += [Socios]
    // Todos los valores del objeto explícito se añaden (en el mismo orden)
    // al objeto implícito. No se añadirá un Socio cuando el valor de su campo
    // IdSocio ya se encuentra en el objeto implícito.
    // Parámetros:
    //      otro: Objeto Socios cuyos elementos se añadirán.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Socios& operator += (const Socios& otro);

    // Versión 2: [Socios] += [Socio]
    // Añade un dato Socio al final del objeto implícito.
    // No se añadirá si su IdSocio ya existe en la colección.
    // Parámetros:
    //      socio: Objeto Socio a añadir.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Socios& operator+=(const Socio& socio);

    // OPERADORES ARITMÉTICOS DE ELIMINACIÓN

    // Versión 1: [Socios]- [Socios]
    // Elimina de una copia del objeto implícito los datos Socio cuyo
    // campo clave
    // (IdSocio) esté presente en los datos Socio del objeto explícito.
    // Parámetros:
    //      otro: Objeto Socios cuyos IdSocio servirán para eliminar.
    // Devuelve:
    //      Un nuevo objeto Socios con los elementos eliminados si procede.
    Socios operator - (const Socios & otro) const;

    // Versión 2: [Socios]- [Socio]
    // Elimina de una copia del objeto Socios el dato Socio cuyo campo clave
    // (IdSocio) sea igual al del valor incluido en el objeto Socio.
    // Parámetros:
    //      socio: Objeto Socio cuyo IdSocio servirá para eliminar.
    // Devuelve:
    //      Un nuevo objeto Socios con el elemento eliminado si procede.
    Socios operator - (const Socio & socio) const;

    // Versión 3: [Socios]- [int]
    // Elimina de una copia del objeto Socios el dato Socio cuyo campo clave
    // (IdSocio) sea igual al int dado.
    // Parámetros:
    //      id: Valor entero del IdSocio a eliminar.
    // Devuelve:
    //      Un nuevo objeto Socios con el elemento eliminado si procede.
    Socios operator - (int id) const;

    // OPERADORES COMBINADOS DE ELIMINACIÓN

    // Versión 1: [Socios]-= [Socios]
    // Elimina del objeto implícito los datos Socio cuyo campo clave (IdSocio)
    // coincida con algún dato Socio del objeto explícito.
    // Parámetros:
    //      otro: Objeto Socios cuyos IdSocio servirán para eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Socios& operator -= (const Socios& otro);

    // Versión 2: [Socios]-= [Socio]
    // Elimina del objeto implícito el dato Socio cuyo campo clave (IdSocio)
    // sea igual al valor dado.
    // Parámetros:
    //      socio: Objeto Socio cuyo IdSocio servirá para eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Socios& operator -= (const Socio& socio);

    // Versión 3: [Socios]-= [int]
    // Elimina del objeto implícito el dato Socio cuyo campo clave (IdSocio)
    // sea igual al int dado.
    // Parámetros:
    //      id: Valor entero del IdSocio a eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Socios& operator -= (int id);

    /************************************************************************/
    // Operador de entrada
    // Lee una serie de objetos Socio desde un flujo de entrada.
    // Se espera que cada objeto Socio esté delimitado por un salto de línea.
    // La lectura se detiene al alcanzar el final del archivo.
    // Parámetros:
    //      is: Flujo de entrada desde el que se leerán los datos.
    //      socios: Objeto Socios donde se almacenarán los datos leídos.
    // Devuelve:
    //      El flujo de entrada modificado.
    friend istream & operator>>(istream & is, Socios & socios);

    /************************************************************************/
    // Operador de salida
    // Escribe una serie de objetos Socio en un flujo de salida.
    // Cada objeto Socio se escribe en una nueva línea.
    // Parámetros:
    //      os: Flujo de salida donde se escribirán los datos.
    //      socios: Objeto Socios que contiene los datos a escribir.
    // Devuelve:
    //      El flujo de salida modificado.
    friend ostream & operator<<(ostream & os, const Socios & socios);

    /************************************************************************/
    // Método de escritura
    // Guarda un dato Socios en un fichero de texto llamado nombre.
    // Si la colección está vacía no se crea el fichero.
    // La colección no se modifica.
    void EscribirSocio(const string & nombre) const;

    /************************************************************************/
    // Método de lectura
    // Lee un dato Socios desde un fichero de texto llamado nombre.
    // La colección siempre se modifica.
    // Si contuviera algún dato, su contenido será sustituido por
    // los datos leídos.
    void LeerSocios(const string & nombre);

private:

    /***********************************************************************/
    // Devuelve el socio en la posición especificada.
    // Parámetros:
    // - pos: int - Posición del socio a devolver (1-indexada).
    // PRE: 1 <= pos <= TotalUtilizados()
    // Devuelve: Socio - El socio en la posición especificada.
    /***********************************************************************/
    Socio & Elemento (const int pos);    

    // Sobrecarga const.
    const Socio & Elemento(const int pos) const;

    /************************************************************************/
    // Lee de un flujo los datos "Socios". No libera memoria.
    // Parámetros:
    // - is, flujo de entrada.
    // El flujo debe tener un formato correcto
    void LeeFlujoSocios (istream & is);
};

#endif