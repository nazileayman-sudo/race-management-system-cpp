/************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero de cabecera asociado al tipo Participaciones
//
// Participaciones: Clase que gestiona una colección (dinámica en este caso)
//                  de objetos Participacion.
// 
// Fichero: Participaciones.h
//
/************************************************************************/

#ifndef PARTICIPACIONES_H
#define PARTICIPACIONES_H

#include <string>
#include <iostream>
#include "Participacion.h"

using namespace std;


class Participaciones {
private:
    static const int TAM_BLOQUE = 10;
    Participacion * las_participaciones; // Puntero a un array dinámico
                                         // de objetos Participacion
    int usados; // Número de elementos usados
    int capacidad; // Capacidad del array

public:

    /************************************************************************/
    // Operador de asignación.
    // Parámetros:
    //      otro, el objeto Participaciones que se va a copiar.
    // Devuelve: una referencia al objeto actual.
    // POST: Se copian los datos del objeto "otro" al objeto actual,
    //       liberando primero la memoria ocupada por el objeto actual.
    Participaciones & operator=(const Participaciones& otro);

    /************************************************************************/
    // Constructor por defecto
    // Se crea un objeto vacio
    Participaciones ();

    /************************************************************************/
    // Constructor con argumentos.
    // Parámetros:
    //      capacidad_inicial, capacidad inicial de la colección.
    // Devuelve: un objeto de la clase Participaciones.
    // PRE: 1 <= capacidad o nada
    Participaciones(int capacidad);

    /************************************************************************/
    // Constructor de copia.
    // Parámetros:
    //      otro, la colección de la que se copiarán los valores.
    // Devuelve: un objeto de la clase Participaciones.
    Participaciones(const Participaciones & otro);

    /************************************************************************/
    // Constructor para un objeto Participaciones a partir de un fichero
    Participaciones(const string & nombre);

    /************************************************************************/
    // Destructor.
    // Libera la memoria ocupada por la colección.
    ~Participaciones();

    /************************************************************************/
    // Devuelve el número de elementos usados en la colección.
    // Parámetros: (no hay parámetros).
    // Devuelve: el número de elementos usados.
    int Usados() const;

    /************************************************************************/
    // Devuelve la capacidad total de la colección.
    // Parámetros: (no hay parámetros).
    // Devuelve: la capacidad total de la colección.
    int Capacidad() const;

    /************************************************************************/
    // Consulta si la colección está vacía.
    // Parámetros: (no hay parámetros).
    // Devuelve: true si la colección está vacía, false en caso contrario.
    bool EstaVacio() const;

    /************************************************************************/
    // Elimina todos los valores de la colección.
    // Parámetros: (no hay parámetros).
    // Devuelve: (no devuelve nada).
    // POST: EstaVacio() == true
    // POST: Capacidad() == TAM_INICIAL
    void EliminaTodos();

    /************************************************************************/
    // Inserta un valor en una posición específica.
    // Parámetros:
    //      valor, el valor que se añade a la colección.
    //      pos, la posición donde se insertará el valor.
    // PRE: 1 <= pos <= Usados() + 1
    void Inserta(const Participacion & valor, int pos);

    /************************************************************************/
    // Elimina un valor en una posición específica.
    // Parámetros:
    //      pos, la posición del valor a eliminar.
    // PRE: 1 <= pos <= Usados()
    void Elimina(int pos);

    /************************************************************************/
    // Devuelve la posición de un dato Participacion, dado su IdSocio
    // e IdCarrera.
    // Parámetros:
    //      el_IdSocio, el identificador del socio cuya participación se busca.
    //      el_IdCarrera, el identificador de la
    //      participacion cuya participación se busca.
    // Devuelve: la posición de la participación, o -1 si no está registrada.
    int PosParticipacionPorId(int el_IdSocio, int el_IdCarrera) const;

    /************************************************************************/
    // Devuelve un objeto Participacion, dado su IdSocio e IdCarrera.
    // Parámetros:
    //      el_IdSocio, el identificador del socio cuya participación se busca.
    //      el_IdCarrera, el identificador de la participacion cuya
    //      participación se
    //      busca.
    // Devuelve: un objeto Participacion correspondiente a los identificadores,
    //           o un objeto vacío si no está registrado.
    Participacion GetParticipacionPorId(int el_IdSocio,
                                        int el_IdCarrera) const;

    /************************************************************************/
    // Devuelve la posición de un dato Participacion, dado su IdSocio e
    // IdCarrera.
    // Parámetros:
    //      el_IdSocio, el identificador del socio cuya participación se busca.
    //      el_IdCarrera, el identificador de la
    //      participacion cuya participación se busca.
    // Devuelve: la posición de la participación, o -1 si no está registrada.
    int ExisteParticipacionPorId(int el_IdSocio,
                                              int el_IdCarrera) const;

    /************************************************************************/
    // Serializa la colección.
    // Parámetros:
    //      titulo, título opcional para la serialización.
    // Devuelve: un string que representa la colección.
    string ToString(const string titulo = "") const;

        // OPERADORES DE ACCESO

    // Accede (lectura/escritura) a un elemento de la colección dada su
    // posición.
    // Las posiciones se numeran desde 1.
    // Parámetros:
    //      pos: Posición del elemento a acceder (desde 1).
    // Devuelve:
    //      Referencia al elemento en la posición indicada.
    Participacion& operator[](int pos);

    // Versión constante del operador [].
    const Participacion & operator[](int pos) const;

    // Accede (lectura/escritura) a un elemento de la colección dada su
    // posición.
    // Las posiciones se numeran desde 1.
    // Parámetros:
    //      pos: Posición del elemento a acceder (desde 1).
    // Devuelve:
    //      Referencia al elemento en la posición indicada.
    Participacion & operator()(int pos);

    // Versión constante del operador ().
    const Participacion & operator()(int pos) const;

    // OPERADORES LÓGICOS

    // Compara si dos objetos Participaciones son iguales.
    // Dos objetos Participaciones son iguales si contienen el
    // mismo número de objetos y
    // con los mismos IdCarrera (sin importar el orden).
    // Parámetros:
    //      otro: Otro objeto Participaciones para comparar.
    // Devuelve:
    //      true si son iguales, false en caso contrario.
    bool operator==(const Participaciones& otro) const;

    // Compara si dos objetos Participaciones son diferentes.
    // Parámetros:
    //      otro: Otro objeto Participaciones para comparar.
    // Devuelve:
    //      true si son diferentes, false en caso contrario.
    bool operator!=(const Participaciones& otro) const;

    // Compara si el primer objeto Participaciones tiene más elementos que el
    // segundo.
    // Parámetros:
    //      otro: Otro objeto Participaciones para comparar.
    // Devuelve:
    //      true si el primero tiene más elementos, false en caso contrario.
    bool operator>(const Participaciones& otro) const;

    // Compara si el primer objeto Participaciones tiene más o igual elementos
    // que el segundo.
    // Parámetros:
    //      otro: Otro objeto Participaciones para comparar.
    // Devuelve:
    //      true si el primero tiene más o igual elementos, false en caso
    // contrario.
    bool operator>=(const Participaciones& otro) const;

    // Compara si el primer objeto Participaciones tiene menos elementos que el
    // segundo.
    // Parámetros:
    //      otro: Otro objeto Participaciones para comparar.
    // Devuelve:
    //      true si el primero tiene menos elementos, false en caso contrario.
    bool operator<(const Participaciones& otro) const;

    // Compara si el primer objeto Participaciones tiene menos o igual elementos
    // que el segundo.
    // Parámetros:
    //      otro: Otro objeto Participaciones para comparar.
    // Devuelve:
    //      true si el primero tiene menos o igual elementos, false en
    // caso contrario.
    bool operator<=(const Participaciones& otro) const;

    // Implementa la intersección matemática.
    // Devuelve un nuevo objeto Participaciones que contiene todos los datos
    // Participacion comunes
    // entre los dos operandos Participaciones. No modifica ningún operando.
    // Para la comparación considera únicamente el campo IdCarrera.
    // Parámetros:
    //      otro: Otro objeto Participaciones para realizar la intersección.
    // Devuelve:
    //      Un nuevo objeto Participaciones con los elementos comunes.
    Participaciones operator*(const Participaciones& otro) const;

    // OPERADORES DE INCLUSIÓN/PERTENENCIA

    // Versión 1: [Participaciones] && [Participaciones]
    // Comprueba si el primer objeto Participaciones contiene todos los datos
    // que están 
    // en el segundo objeto Participaciones.
    // Parámetros:
    //      otro: Otro objeto Participaciones para verificar inclusión.
    // Devuelve:
    //      true si el segundo es subconjunto del primero, false en caso
    //      contrario.
    friend bool operator&&(const Participaciones & participaciones,
                           const Participaciones & otro);

    // Versión 2: [Participaciones] && [Participacion] 
    // Comprueba si el objeto Participaciones contiene al dato Participacion.
    // Solo se compara el campo IdCarrera.
    // Parámetros:
    //      participacion: Objeto Participacion para verificar pertenencia.
    // Devuelve:
    //      true si el participacion está contenido en Participaciones, 
    //      false en caso contrario.
    friend bool operator&&(const Participaciones & participaciones,
                           const Participacion & participacion);

    // Versión 3: [Participacion] && [Participaciones]
    // Comprueba si el dato Participacion está contenido en el objeto
    // Participaciones.
    // Solo se compara el campo IdCarrera.
    // Parámetros:
    //      participacion: Objeto Participacion para verificar pertenencia.
    //      participaciones: Objeto Participaciones donde buscar.
    // Devuelve:
    //      true si el participacion está contenido en Participaciones,
    //      false en caso contrario.
    friend bool operator && (const Participacion & participacion,
                             const Participaciones & participaciones);

    // Versión 4: [Participaciones] && [int]
    // Comprueba si el objeto Participaciones contiene un dato Participacion
    // cuyo campo
    // IdCarrera
    // coincide con el int dado.
    // Parámetros:
    //      id: Valor entero del IdCarrera a buscar.
    // Devuelve:
    //      true si existe un participacion con ese IdCarrera, false en caso
    //      contrario.
    friend bool operator&&(const Participaciones & participaciones,
                           const int id);

    // Versión 5: [int] && [Participaciones]
    // Comprueba si el valor int dado coincide con el valor de algún
    //campo IdCarrera
    // de un dato Participacion del objeto Participaciones.
    // Parámetros:
    //      id: Valor entero del IdCarrera a buscar.
    //      participaciones: Objeto Participaciones donde buscar.
    // Devuelve:
    //      true si existe un participacion con ese IdCarrera, false en caso
    //      contrario.
    friend bool operator&&(const int id,
                           const Participaciones & participaciones);

    // OPERADORES ARITMÉTICOS DE ADICIÓN

    // Versión 1: [Participaciones] + [Participaciones]
    // Concatena dos datos Participaciones en uno nuevo.
    // Los valores del segundo (operando de la derecha) se añaden
    // (en el mismo orden)
    // en una copia del primero. No se añadirá un objeto Participacion 
    // si su IdCarrera ya existe.
    // Parámetros:
    //      otro: Objeto Participaciones a concatenar.
    // Devuelve:
    //      Un nuevo objeto Participaciones con la unión de ambos.
    friend Participaciones operator + (const Participaciones & uno,
                                       const Participaciones& otro);

    // Versión 2: [Participaciones] + [Participacion]
    // Añade un dato Participacion al final de una copia del objeto
    // Participaciones.
    // No se añadirá si su IdCarrera ya existe en la colección.
    // Parámetros:
    //      participacion: Objeto Participacion a añadir.
    // Devuelve:
    //      Un nuevo objeto Participaciones con el participacion
    //      añadido si procede.
    friend Participaciones operator + (const Participaciones & participaciones,
                                       const Participacion & participacion);

    // Versión 3: [Participacion] + [Participaciones]
    // Inserta el dato Participacion al principio de una copia del objeto
    // Participaciones.
    // No se añadirá si su IdCarrera ya existe en la colección.
    // Parámetros:
    //      participacion: Objeto Participacion a insertar.
    //      participaciones: Objeto Participaciones donde insertar.
    // Devuelve:
    //      Un nuevo objeto Participaciones con el participacion insertado
    //      si procede.
    friend Participaciones operator + (const Participacion & participacion, 
                                       const Participaciones & participaciones);

    // OPERADORES COMBINADOS DE ADICIÓN

    // Versión 1: [Participaciones] += [Participaciones]
    // Todos los valores del objeto explícito se añaden (en el mismo orden)
    // al objeto implícito. No se añadirá un Participacion cuando el valor
    // de su campo
    // IdCarrera ya se encuentra en el objeto implícito.
    // Parámetros:
    //      otro: Objeto Participaciones cuyos elementos se añadirán.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Participaciones& operator += (const Participaciones& otro);

    // Versión 2: [Participaciones] += [Participacion]
    // Añade un dato Participacion al final del objeto implícito.
    // No se añadirá si su IdCarrera ya existe en la colección.
    // Parámetros:
    //      participacion: Objeto Participacion a añadir.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Participaciones& operator+=(const Participacion& participacion);

    // OPERADORES ARITMÉTICOS DE ELIMINACIÓN

    // Versión 1: [Participaciones]- [Participaciones]
    // Elimina de una copia del objeto implícito los datos Participacion cuyo
    // campo clave
    // (IdCarrera) esté presente en los datos Participacion del objeto
    // explícito.
    // Parámetros:
    //      otro: Objeto Participaciones cuyos IdCarrera servirán para eliminar.
    // Devuelve:
    //      Un nuevo objeto Participaciones con los elementos eliminados
    //      si procede.
    Participaciones operator - (const Participaciones & otro) const;

    // Versión 2: [Participaciones]- [Participacion]
    // Elimina de una copia del objeto Participaciones el dato Participacion
    // cuyo campo clave
    // (IdCarrera) sea igual al del valor incluido en el objeto Participacion.
    // Parámetros:
    //      participacion: Objeto Participacion cuyo IdCarrera servirá para
    //                     eliminar.
    // Devuelve:
    //      Un nuevo objeto Participaciones con el elemento eliminado si
    //      procede.
    Participaciones operator - (const Participacion & participacion) const;

    // Versión 3: [Participaciones]- [int]
    // Elimina de una copia del objeto Participaciones el dato Participacion
    // cuyo campo clave (IdCarrera) sea igual al int dado.
    // Parámetros:
    //      id: Valor entero del IdCarrera a eliminar.
    // Devuelve:
    //      Un nuevo objeto Participaciones con el elemento eliminado
    //      si procede.
    Participaciones operator - (int id) const;

    // OPERADORES COMBINADOS DE ELIMINACIÓN

    // Versión 1: [Participaciones]-= [Participaciones]
    // Elimina del objeto implícito los datos Participacion cuyo campo clave
    // (IdCarrera)
    // coincida con algún dato Participacion del objeto explícito.
    // Parámetros:
    //      otro: Objeto Participaciones cuyos IdCarrera servirán para eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Participaciones& operator -= (const Participaciones& otro);

    // Versión 2: [Participaciones]-= [Participacion]
    // Elimina del objeto implícito el dato Participacion cuyo campo
    // clave (IdCarrera) sea igual al valor dado.
    // Parámetros:
    //      participacion: Objeto Participacion cuyo IdCarrera servirá
    //      para eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Participaciones& operator -= (const Participacion& participacion);

    // Versión 3: [Participaciones]-= [int]
    // Elimina del objeto implícito el dato Participacion cuyo
    // campo clave (IdCarrera) sea igual al int dado.
    // Parámetros:
    //      id: Valor entero del IdCarrera a eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Participaciones& operator -= (int id);

    /************************************************************************/
    // Operador de entrada
    // Lee una serie de objetos Participacion desde un flujo de entrada.
    // Se espera que cada objeto Participacion esté delimitado por un salto
    // de línea. La lectura se detiene al alcanzar el final del archivo.
    // Parámetros:
    //      is: Flujo de entrada desde el que se leerán los datos.
    //      participaciones: Objeto Participaciones con los datos leídos.
    // Devuelve:
    //      El flujo de entrada modificado.
    friend istream & operator>>(istream & is, Participaciones
                                & participaciones);

    /************************************************************************/
    // Operador de salida
    // Escribe una serie de objetos Participacion en un flujo de salida.
    // Cada objeto Participacion se escribe en una nueva línea.
    // Parámetros:
    //      os: Flujo de salida donde se escribirán los datos.
    //      participaciones: Objeto Participaciones con los datos a escribir.
    // Devuelve:
    //      El flujo de salida modificado.
    friend ostream & operator<<(ostream & os, const Participaciones
                                & participaciones);


    /************************************************************************/
    // Método de escritura
    // Guarda un dato Participaciones en un fichero de texto llamado nombre.
    // Si la colección está vacía no se crea el fichero.
    // La colección no se modifica.
    void EscribirParticipacion(const string & nombre) const;

    /************************************************************************/
    // Método de lectura
    // Lee un dato Participaciones desde un fichero de texto llamado nombre.
    // La colección siempre se modifica. Si contuviera algún dato, será
    // sustituido por los datos leídos. Si el fichero no es válido, queda vacía.
    void LeerParticipaciones(const string & nombre);

private:
    /************************************************************************/
    // Reserva memoria para los datos de la colección.
    // Parámetros:
    //      num_casillas, número de elementos a reservar.
    // PRE: num_casillas >= 0
    void ReservarMemoria(const int num_casillas = TAM_BLOQUE);

    /************************************************************************/
    // Libera la memoria ocupada por la colección.
    void LiberarMemoria();

    /************************************************************************/
    // Copia los datos desde otro objeto de la clase.
    // Parámetros:
    //      otro, la colección de la que se copiarán los datos.
    // PRE: Se ha reservado memoria para los datos.
    void CopiarDatos(const Participaciones & otro);

    /************************************************************************/
    // Redimensiona el vector dinámico.
    // Además, copia todos los datos en el "nuevo" vector.
    void Redimensiona();

    /************************************************************************/
    // Reajusta el vector para que Capacidad() == Usados()
    void Reajustar();

    /************************************************************************/
    // Devuelve una referencia al elemento de la posición "pos".
    // Parámetros:
    //      pos, posición del elemento a devolver.
    // PRE: 1 <= pos <= Usados()
    // Devuelve: una referencia al elemento en la posición especificada.
    Participacion & Elemento(const int pos);

    /************************************************************************/
    // Sobrecargada const
    const Participacion & Elemento(const int pos) const;

    /************************************************************************/
    // Añade un valor al vector dinámico.
    // El nuevo elemento se coloca al final del vector.
    // Parámetros:
    //      valor, el valor que se añade a la colección.
    // NOTA: Si no hay espacio libre, se pide espacio adicional.
    void Aniade(const Participacion & valor);

    /************************************************************************/
    // Lee de un flujo los datos "Participaciones". No libera memoria.
    // Parámetros:
    // - is, flujo de entrada.
    // El flujo debe tener un formato correcto
    void LeeFlujoParticipaciones (istream & is);


};

#endif