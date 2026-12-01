/************************************************************************/
// METODOLOGIA DE LA PROGRAMACION
//
//
// Fichero de cabecera asociado al tipo Carreras
//
// Carreras: Clase que gestiona una colección dinámica de objetos Carrera.
// 
// Fichero: Carreras.h
//
/************************************************************************/

#ifndef CARRERAS_H
#define CARRERAS_H

#include <string>
#include <iostream>
#include "Carrera.h"

using namespace std;

/************************************************************************/
// Definiciones de tipos

class Carreras {
private:
    static const int TAM_BLOQUE = 20;
    Carrera * las_carreras; // Puntero a un array dinámico de objetos Carrera
    int usados; // Número de elementos usados
    int capacidad; // Capacidad del array

public:

    /************************************************************************/
    // Operador de asignación.
    // Parámetros:
    //      otro, el objeto Carreras que se va a copiar.
    // Devuelve: una referencia al objeto actual.
    // POST: Se copian los datos del objeto "otro" al objeto actual,
    //       liberando primero la memoria ocupada por el objeto actual.
    Carreras & operator=(const Carreras& otro);

    /************************************************************************/
    // Constructor por defecto
    // Se crea un objeto vacio
    Carreras ();

    /************************************************************************/
    // Constructor con argumentos.
    // Parámetros:
    //      capacidad_inicial, capacidad inicial de la colección.
    // Devuelve: un objeto de la clase Carreras.
    // PRE: 1 <= capacidad o nada
    Carreras(int capacidad);

    /************************************************************************/
    // Constructor de copia.
    // Parámetros:
    //      otro, la colección de la que se copiarán los valores.
    // Devuelve: un objeto de la clase Carreras.
    Carreras(const Carreras & otro);

    /************************************************************************/
    // Constructor para un objeto Carreras a partir de la
    // información guardada en un fichero de texto "nombre"
    Carreras(const string & nombre);

    /************************************************************************/
    // Destructor.
    // Libera la memoria ocupada por la colección.
    ~Carreras();

    /***********************************************************************/
    // Ordena las carreras en la secuencia (por inserción)
    // , basado en el identificador dE la carrera (IdCarrera).
    /***********************************************************************/
    void Ordena();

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
    // POST: Capacidad() == TAM_BLOQUE
    void EliminaTodos();

    /************************************************************************/
    // Inserta un valor en una posición específica.
    // Parámetros:
    //      valor, el valor que se añade a la colección.
    //      pos, la posición donde se insertará el valor.
    // PRE: 1 <= pos <= Usados() + 1
    void Inserta(const Carrera & valor, int pos);

    /************************************************************************/
    // Elimina un valor en una posición específica.
    // Parámetros:
    //      pos, la posición del valor a eliminar.
    // PRE: 1 <= pos <= Usados()
    void Elimina(int pos);

    /************************************************************************/
    // Devuelve la posición de un dato Carrera, dado su IdCarrera.
    // Parámetros:
    //      el_IdCarrera, el identificador de la carrera a buscar.
    // Devuelve: la posición de la carrera, o -1 si no está registrada.
    int PosCarreraPorId(int el_IdCarrera) const;

    /************************************************************************/
    // Devuelve un dato Carrera, dado su IdCarrera.
    // Parámetros:
    //      el_IdCarrera, el identificador de la carrera a buscar.
    // Devuelve: un objeto Carrera, o un objeto vacío si no está registrado.
    Carrera GetCarreraPorId(int el_IdCarrera) const;

    /***********************************************************************/
    // Devuelve una secuencia de carreras que pertenecen al circuito
    // identificado por el_IdCircuito. Si no hay carreras para ese circuito,
    // devuelve una secuencia vacía.
    Carreras GetCarrerasPorCircuito(int el_IdCircuito);

    /***********************************************************************/
    // Devuelve true si existe una Carrera con un Id que recibe como parámetro
    //la funcion. Si no hay carrera con dicho Id,
    // devuelve false
    bool ExisteCarreraPorId(int el_IdCarrera) const;

    /************************************************************************/
    // Serializa la colección.
    // Parámetros:
    //      titulo, título opcional para la serialización.
    // Devuelve: un string que representa la colección.
    string ToString(bool detalle) const;

    // OPERADORES DE ACCESO

    // Accede (lectura/escritura) a un elemento de la colección dada su
    // posición.
    // Las posiciones se numeran desde 1.
    // Parámetros:
    //      pos: Posición del elemento a acceder (desde 1).
    // Devuelve:
    //      Referencia al elemento en la posición indicada.
    Carrera& operator[](int pos);

    // Versión constante del operador [].
    const Carrera & operator[](int pos) const;

    // Accede (lectura/escritura) a un elemento de la colección dada su
    // posición.
    // Las posiciones se numeran desde 1.
    // Parámetros:
    //      pos: Posición del elemento a acceder (desde 1).
    // Devuelve:
    //      Referencia al elemento en la posición indicada.
    Carrera & operator()(int pos);

    // Versión constante del operador ().
    const Carrera & operator()(int pos) const;

    // OPERADORES LÓGICOS

    // Compara si dos objetos Carreras son iguales.
    // Dos objetos Carreras son iguales si contienen el mismo número de objetos
    // y
    // con los mismos IdCarrera (sin importar el orden).
    // Parámetros:
    //      otro: Otro objeto Carreras para comparar.
    // Devuelve:
    //      true si son iguales, false en caso contrario.
    bool operator==(const Carreras& otro) const;

    // Compara si dos objetos Carreras son diferentes.
    // Parámetros:
    //      otro: Otro objeto Carreras para comparar.
    // Devuelve:
    //      true si son diferentes, false en caso contrario.
    bool operator!=(const Carreras& otro) const;

    // Compara si el primer objeto Carreras tiene más elementos que el segundo.
    // Parámetros:
    //      otro: Otro objeto Carreras para comparar.
    // Devuelve:
    //      true si el primero tiene más elementos, false en caso contrario.
    bool operator>(const Carreras& otro) const;

    // Compara si el primer objeto Carreras tiene más o igual elementos que
    // el segundo.
    // Parámetros:
    //      otro: Otro objeto Carreras para comparar.
    // Devuelve:
    //      true si el primero tiene más o igual elementos, false en caso
    // contrario.
    bool operator>=(const Carreras& otro) const;

    // Compara si el primer objeto Carreras tiene menos elementos que el
    // segundo.
    // Parámetros:
    //      otro: Otro objeto Carreras para comparar.
    // Devuelve:
    //      true si el primero tiene menos elementos, false en caso contrario.
    bool operator<(const Carreras& otro) const;

    // Compara si el primer objeto Carreras tiene menos o igual elementos
    // que el segundo.
    // Parámetros:
    //      otro: Otro objeto Carreras para comparar.
    // Devuelve:
    //      true si el primero tiene menos o igual elementos, false en
    // caso contrario.
    bool operator<=(const Carreras& otro) const;

    // Implementa la intersección matemática.
    // Devuelve un nuevo objeto Carreras que contiene todos los datos
    // Carrera comunes
    // entre los dos operandos Carreras. No modifica ningún operando.
    // Para la comparación considera únicamente el campo IdCarrera.
    // Parámetros:
    //      otro: Otro objeto Carreras para realizar la intersección.
    // Devuelve:
    //      Un nuevo objeto Carreras con los elementos comunes.
    Carreras operator*(const Carreras& otro) const;

    // OPERADORES DE INCLUSIÓN/PERTENENCIA

    // Versión 1: [Carreras] && [Carreras]
    // Comprueba si el primer objeto Carreras contiene todos los datos que están 
    // en el segundo objeto Carreras.
    // Parámetros:
    //      otro: Otro objeto Carreras para verificar inclusión.
    // Devuelve:
    //      true si el segundo es subconjunto del primero, false en caso
    //      contrario.
    friend bool operator&&(const Carreras & carreras, const Carreras & otro);

    // Versión 2: [Carreras] && [Carrera] 
    // Comprueba si el objeto Carreras contiene al dato Carrera.
    // Solo se compara el campo IdCarrera.
    // Parámetros:
    //      carrera: Objeto Carrera para verificar pertenencia.
    // Devuelve:
    //      true si el carrera está contenido en Carreras, false en caso
    //      contrario.
    friend bool operator&&(const Carreras & carreras, const Carrera & carrera);

    // Versión 3: [Carrera] && [Carreras]
    // Comprueba si el dato Carrera está contenido en el objeto Carreras.
    // Solo se compara el campo IdCarrera.
    // Parámetros:
    //      carrera: Objeto Carrera para verificar pertenencia.
    //      carreras: Objeto Carreras donde buscar.
    // Devuelve:
    //      true si el carrera está contenido en Carreras, false en caso
    //      contrario.
    friend bool operator && (const Carrera & carrera, const Carreras &
                             carreras);

    // Versión 4: [Carreras] && [int]
    // Comprueba si el objeto Carreras contiene un dato Carrera cuyo campo
    // IdCarrera
    // coincide con el int dado.
    // Parámetros:
    //      id: Valor entero del IdCarrera a buscar.
    // Devuelve:
    //      true si existe un carrera con ese IdCarrera, false en caso
    //      contrario.
    friend bool operator&&(const Carreras & carreras, const int id);

    // Versión 5: [int] && [Carreras]
    // Comprueba si el valor int dado coincide con el valor de algún
    //campo IdCarrera
    // de un dato Carrera del objeto Carreras.
    // Parámetros:
    //      id: Valor entero del IdCarrera a buscar.
    //      carreras: Objeto Carreras donde buscar.
    // Devuelve:
    //      true si existe un carrera con ese IdCarrera, false en caso
    //      contrario.
    friend bool operator&&(const int id, const Carreras & carreras);

    // OPERADORES ARITMÉTICOS DE ADICIÓN

    // Versión 1: [Carreras] + [Carreras]
    // Concatena dos datos Carreras en uno nuevo.
    // Los valores del segundo (operando de la derecha) se añaden
    // (en el mismo orden)
    // en una copia del primero. No se añadirá un objeto Carrera si su IdCarrera
    // ya existe.
    // Parámetros:
    //      otro: Objeto Carreras a concatenar.
    // Devuelve:
    //      Un nuevo objeto Carreras con la unión de ambos.
    friend Carreras operator + (const Carreras & uno, const Carreras& otro);

    // Versión 2: [Carreras] + [Carrera]
    // Añade un dato Carrera al final de una copia del objeto Carreras.
    // No se añadirá si su IdCarrera ya existe en la colección.
    // Parámetros:
    //      carrera: Objeto Carrera a añadir.
    // Devuelve:
    //      Un nuevo objeto Carreras con el carrera añadido si procede.
    friend Carreras operator + (const Carreras & carreras, const Carrera &
                                carrera);

    // Versión 3: [Carrera] + [Carreras]
    // Inserta el dato Carrera al principio de una copia del objeto Carreras.
    // No se añadirá si su IdCarrera ya existe en la colección.
    // Parámetros:
    //      carrera: Objeto Carrera a insertar.
    //      carreras: Objeto Carreras donde insertar.
    // Devuelve:
    //      Un nuevo objeto Carreras con el carrera insertado si procede.
    friend Carreras operator + (const Carrera & carrera, const Carreras &
                                carreras);

    // OPERADORES COMBINADOS DE ADICIÓN

    // Versión 1: [Carreras] += [Carreras]
    // Todos los valores del objeto explícito se añaden (en el mismo orden)
    // al objeto implícito. No se añadirá un Carrera cuando el valor de su campo
    // IdCarrera ya se encuentra en el objeto implícito.
    // Parámetros:
    //      otro: Objeto Carreras cuyos elementos se añadirán.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Carreras& operator += (const Carreras& otro);

    // Versión 2: [Carreras] += [Carrera]
    // Añade un dato Carrera al final del objeto implícito.
    // No se añadirá si su IdCarrera ya existe en la colección.
    // Parámetros:
    //      carrera: Objeto Carrera a añadir.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Carreras& operator+=(const Carrera& carrera);

    // OPERADORES ARITMÉTICOS DE ELIMINACIÓN

    // Versión 1: [Carreras]- [Carreras]
    // Elimina de una copia del objeto implícito los datos Carrera cuyo
    // campo clave
    // (IdCarrera) esté presente en los datos Carrera del objeto explícito.
    // Parámetros:
    //      otro: Objeto Carreras cuyos IdCarrera servirán para eliminar.
    // Devuelve:
    //      Un nuevo objeto Carreras con los elementos eliminados si procede.
    Carreras operator - (const Carreras & otro) const;

    // Versión 2: [Carreras]- [Carrera]
    // Elimina de una copia del objeto Carreras el dato Carrera cuyo campo clave
    // (IdCarrera) sea igual al del valor incluido en el objeto Carrera.
    // Parámetros:
    //      carrera: Objeto Carrera cuyo IdCarrera servirá para eliminar.
    // Devuelve:
    //      Un nuevo objeto Carreras con el elemento eliminado si procede.
    Carreras operator - (const Carrera & carrera) const;

    // Versión 3: [Carreras]- [int]
    // Elimina de una copia del objeto Carreras el dato Carrera cuyo campo clave
    // (IdCarrera) sea igual al int dado.
    // Parámetros:
    //      id: Valor entero del IdCarrera a eliminar.
    // Devuelve:
    //      Un nuevo objeto Carreras con el elemento eliminado si procede.
    Carreras operator - (int id) const;

    // OPERADORES COMBINADOS DE ELIMINACIÓN

    // Versión 1: [Carreras]-= [Carreras]
    // Elimina del objeto implícito los datos Carrera cuyo campo clave
    // (IdCarrera)
    // coincida con algún dato Carrera del objeto explícito.
    // Parámetros:
    //      otro: Objeto Carreras cuyos IdCarrera servirán para eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Carreras& operator -= (const Carreras& otro);

    // Versión 2: [Carreras]-= [Carrera]
    // Elimina del objeto implícito el dato Carrera cuyo campo clave (IdCarrera)
    // sea igual al valor dado.
    // Parámetros:
    //      carrera: Objeto Carrera cuyo IdCarrera servirá para eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Carreras& operator -= (const Carrera& carrera);

    // Versión 3: [Carreras]-= [int]
    // Elimina del objeto implícito el dato Carrera cuyo campo clave (IdCarrera)
    // sea igual al int dado.
    // Parámetros:
    //      id: Valor entero del IdCarrera a eliminar.
    // Devuelve:
    //      Referencia al objeto implícito modificado.
    Carreras& operator -= (int id);

    /************************************************************************/
    // Operador de entrada
    // Lee una serie de objetos Carrera desde un flujo de entrada.
    // Se espera que cada objeto Carrera esté delimitado por un salto de línea.
    // La lectura se detiene al alcanzar el final del archivo.
    // Parámetros:
    //      is: Flujo de entrada desde el que se leerán los datos.
    //      carreras: Objeto Carreras donde se almacenarán los datos leídos.
    // Devuelve:
    //      El flujo de entrada modificado.
    friend istream & operator>>(istream& is, Carreras& carreras);

    /************************************************************************/
    // Operador de salida
    // Escribe una serie de objetos Carrera en un flujo de salida.
    // Cada objeto Carrera se escribe en una nueva línea.
    // Parámetros:
    //      os: Flujo de salida donde se escribirán los datos.
    //      carreras: Objeto Carreras que contiene los datos a escribir.
    // Devuelve:
    //      El flujo de salida modificado.
    friend ostream & operator<<(ostream & os, const Carreras & carreras);

    /************************************************************************/
    // Método de escritura
    // Guarda un dato Carreras en un fichero de texto llamado nombre.
    // Si la colección está vacía no se crea el fichero.
    // La colección no se modifica.
    void EscribirCarrera(const string & nombre) const;

    /************************************************************************/
    // Método de lectura
    // Lee un dato Carreras desde un fichero de texto llamado nombre.
    // La colección siempre se modifica.
    // Si contuviera algún dato, su contenido será sustituido por los
    // datos leídos.
    void LeerCarreras(const string & nombre);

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
    void CopiarDatos(const Carreras & otro);

    /************************************************************************/
    // Redimensiona el vector dinámico.
    // Además, copia todos los datos en el "nuevo" vector.
    void Redimensiona();

    /************************************************************************/
    // Reajusta el vector para que Capacidad() == Usados()
    void  Reajustar();

    /************************************************************************/
    // Devuelve una referencia al elemento de la posición "pos".
    // Parámetros:
    //      pos, posición del elemento a devolver.
    // PRE: 1 <= pos <= Usados()
    // Devuelve: una referencia al elemento en la posición especificada.
    Carrera & Elemento(const int pos);

    /************************************************************************/
    // Sobrecargada const
    const Carrera & Elemento(const int pos) const;

    /************************************************************************/
    // Lee de un flujo los datos "Carreras". No libera memoria.
    // Parámetros:
    // - is, flujo de entrada.
    // El flujo debe tener un formato correcto
    void LeeFlujoCarreras (istream & is);

    /************************************************************************/
    // Añade un valor al vector dinámico.
    // El nuevo elemento se coloca al final del vector.
    // Parámetros:
    //      valor, el valor que se añade a la colección.
    // NOTA: Si no hay espacio libre, se pide espacio adicional.
    void Aniade(const Carrera & valor);
};

#endif 