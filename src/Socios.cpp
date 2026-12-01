/************************************************************************/
/************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero: Socios.cpp
//
/************************************************************************/
/************************************************************************/

#include "Socios.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <Configuracion.h>


using namespace std;

/***************************************************************************/
/***************************************************************************/
// Constructor sin argumentos
// Inicializa el número de casillas ocupadas a 0.
/***************************************************************************/
Socios::Socios(void) : total_utilizados(0) {}

/***************************************************************************/
/***************************************************************************/
// Constructor
// Crea un objeto Socios a partir de un objeto Socio.
// Inicializa el número de casillas ocupadas a 0.
/***************************************************************************/
// Crea un objeto Socios a partir de un único objeto Socio.
Socios::Socios (const Socio & socio): total_utilizados(0) {
    Aniade(socio);
}

/************************************************************************/
// Constructor para un objeto Socios a partir de la
// información guardada en un fichero de texto "nombre"
Socios::Socios(const string & nombre) : total_utilizados(0) 
{
    ifstream fi(nombre);

    if(fi.is_open()) {
        LeeFlujoSocios(fi);

        fi.close();
    }
}

/***************************************************************************/
/***************************************************************************/
// Devuelve el número de casillas ocupadas
/***************************************************************************/
int Socios::Usados(void) const {
    return total_utilizados;
}

/***************************************************************************/
/***************************************************************************/
// Devuelve el número de casillas disponibles
/***************************************************************************/
int Socios::Capacidad(void) const {
    return TAMANIO;
}

/***************************************************************************/
/***************************************************************************/
// Añade un elemento ("nuevo") al vector.
// PRE: total_utilizados < TAMANIO
// La adición se realiza si hay alguna casilla disponible.
// El nuevo elemento se coloca al final del vector.
/***************************************************************************/
void Socios::Aniade(const Socio& nuevo) {
    if (total_utilizados < TAMANIO) {
        vector_privado[total_utilizados] = nuevo;
        total_utilizados++;
    }
}

/***************************************************************************/
/***************************************************************************/
// Devuelve un elemento de la .
// PRE: 1 <= pos <= Usados()
/***************************************************************************/
Socio & Socios::Elemento (const int pos) {
    return vector_privado[pos-1];
}           

// Sobrecarga const.
const Socio & Socios::Elemento(const int pos) const {
    return vector_privado[pos-1];
} 

/***************************************************************************/
/***************************************************************************/
// Elimina el contenido
/***************************************************************************/
void Socios::EliminaTodos(void) {
    total_utilizados = 0;
}

/***************************************************************************/
/***************************************************************************/
// Compone un string con todos los objetos Socio que están
// almacenados en la  y lo devuelve.
/***************************************************************************/
string Socios::ToString(void) const {
    string cad;
    if (total_utilizados > 0) 
        cad += vector_privado[0].ToString();

    for (int i = 1; i < total_utilizados; i++) {
        cad += vector_privado[i].ToString();
    }

    return cad;
}

/***************************************************************************/
/***************************************************************************/
// Ordena los socios en la  (por inserción),
// basado en el identificador del socio
// (IdSocio).
/***************************************************************************/
void Socios::Ordena() {
    for (int izda = 1; izda < total_utilizados; izda++) {
        Socio min = vector_privado[izda];
        int i = izda - 1;

        while (i >= 0 && vector_privado[i].GetIdSocio()
               > min.GetIdSocio()) {
            vector_privado[i + 1] = vector_privado[i]; 
            i--;
        }
        vector_privado[i + 1] = min;
    }
}

/***************************************************************************/
/***************************************************************************/
// Comprueba si la  está vacía.
// Devuelve: bool - true si está vacía, false en caso contrario.
/***************************************************************************/
bool Socios::EstaVacio() const {
    return total_utilizados == 0;
}

/***************************************************************************/
/***************************************************************************/
// Elimina el socio en la posición especificada.
// Parámetros:
// - pos: int - Posición del socio a eliminar (1-indexada).
// PRE: 1 <= pos <= Usados()
/***************************************************************************/
void Socios::Elimina(int pos) {
    for (int i = pos - 1; i < total_utilizados - 1; i++) {
        vector_privado[i] = vector_privado[i + 1];
    }
    total_utilizados--;
}

/***************************************************************************/
/***************************************************************************/
// Inserta un socio en la posición especificada.
// Parámetros:
// - valor: Socio - El socio a insertar.
// - pos: int - Posición donde se insertará el socio (1-indexada).
// PRE: 1 <= pos <= Usados() + 1
// PRE: Usados() < Capacidad()
/***************************************************************************/
void Socios::Inserta(const Socio & valor, int pos) {
    for (int i = total_utilizados; i >= pos; i--) {
        vector_privado[i] = vector_privado[i - 1];
    }
    vector_privado[pos - 1] = valor; 
    total_utilizados++;
}

/***************************************************************************/
/***************************************************************************/
// Devuelve la posición de un socio, dado su IdSocio.
// Parámetros:
// - el_IdSocio: int - Identificador del socio a buscar.
// Devuelve: la posición del socio, o -1 si no está registrado.
/***************************************************************************/
int Socios::PosSocioPorId(int el_IdSocio) const {
    bool encontrado = false;
    int pos_encontrado = -1;

    for (int i = 0; i < total_utilizados && !encontrado; i++) {
        if (vector_privado[i].GetIdSocio() == el_IdSocio) {
            encontrado = true;
            pos_encontrado = i + 1;
        }
    }

    return pos_encontrado;
}

/***************************************************************************/
/***************************************************************************/
// Devuelve un socio dado su identificador.
// Parámetros:
// - id: int - Identificador del socio a buscar.
// Devuelve: Socio - El socio correspondiente al identificador,
//          o un objeto "vacío" si no existe.
/***************************************************************************/
Socio Socios::GetSocioPorId(int id) const {
    Socio id_encontrado;
    int pos;

    pos = PosSocioPorId(id);

    if (pos != -1) {
        id_encontrado = vector_privado[pos - 1];
    }

    // Devolvemos id_encontrado, que será un objeto vacío si no se encontró
    return id_encontrado; 
}

/***********************************************************************/
// Devuelve true si existe un Socio con un Id que recibe como parámetro
//la funcion. Si no hay socio con dicho Id,
// devuelve false
bool Socios :: ExisteSocioPorId(int el_IdSocio) const
{
    bool existe = false;
    int pos;

    pos = PosSocioPorId(el_IdSocio);

    if (pos != -1)
        existe = true;

    return existe;
}

// OPERADORES DE ACCESO

// Accede (lectura/escritura) a un elemento de la colección dada su
// posición.
// Las posiciones se numeran desde 1.
// Parámetros:
//      pos: Posición del elemento a acceder (desde 1).
// Devuelve:
//      Referencia al elemento en la posición indicada.
Socio & Socios :: operator[](int pos)
{
    return Elemento(pos);
}

// Versión constante del operador [].
const Socio & Socios :: operator[](int pos) const
{
    return Elemento(pos);
}

// Accede (lectura/escritura) a un elemento de la colección dada su
// posición.
// Las posiciones se numeran desde 1.
// Parámetros:
//      pos: Posición del elemento a acceder (desde 1).
// Devuelve:
//      Referencia al elemento en la posición indicada.
Socio & Socios :: operator()(int pos)
{
    return Elemento(pos);
}

// Versión constante del operador ().
const Socio & Socios :: operator()(int pos) const
{
    return Elemento(pos);
}

// OPERADORES LÓGICOS

// Compara si dos objetos Socios son iguales.
// Dos objetos Socios son iguales si contienen el mismo número de objetos y
// con los mismos IdSocio (sin importar el orden).
// Parámetros:
//      otro: Otro objeto Socios para comparar.
// Devuelve:
//      true si son iguales, false en caso contrario.
bool Socios :: operator==(const Socios& otro) const
{
    bool iguales;
    iguales = total_utilizados == otro.total_utilizados;

    if (iguales) {
        for (int i = 1; i <= total_utilizados && iguales; i++)
            if (vector_privado[i] == otro.vector_privado[i])
                iguales = true;
    }
    return iguales;
}

// Compara si dos objetos Socios son diferentes.
// Parámetros:
//      otro: Otro objeto Socios para comparar.
// Devuelve:
//      true si son diferentes, false en caso contrario.
bool Socios :: operator!=(const Socios& otro) const
{
    return !((*this) == otro);
}

// Compara si el primer objeto Socios tiene más elementos que el segundo.
// Parámetros:
//      otro: Otro objeto Socios para comparar.
// Devuelve:
//      true si el primero tiene más elementos, false en caso contrario.
bool Socios :: operator>(const Socios& otro) const
{
    return total_utilizados > otro.total_utilizados;
}

// Compara si el primer objeto Socios tiene más o igual elementos que
// el segundo.
// Parámetros:
//      otro: Otro objeto Socios para comparar.
// Devuelve:
//      true si el primero tiene más o igual elementos, false en caso
// contrario.
bool Socios :: operator>=(const Socios& otro) const
{
     return (((*this) > otro) || ((*this) == otro));
}

// Compara si el primer objeto Socios tiene menos elementos que el segundo.
// Parámetros:
//      otro: Otro objeto Socios para comparar.
// Devuelve:
//      true si el primero tiene menos elementos, false en caso contrario.
bool Socios :: operator<(const Socios& otro) const
{
    return (!(((*this) > otro) || ((*this) == otro)));
}

// Compara si el primer objeto Socios tiene menos o igual elementos
// que el segundo.
// Parámetros:
//      otro: Otro objeto Socios para comparar.
// Devuelve:
//      true si el primero tiene menos o igual elementos, false en
// caso contrario.
bool Socios :: operator<=(const Socios& otro) const
{
    return (((*this) < otro) || ((*this) == otro));
}

// Implementa la intersección matemática.
// Devuelve un nuevo objeto Socios que contiene todos los datos
// Socio comunes
// entre los dos operandos Socios. No modifica ningún operando.
// Para la comparación considera únicamente el campo IdSocio.
// Parámetros:
//      otro: Otro objeto Socios para realizar la intersección.
// Devuelve:
//      Un nuevo objeto Socios con los elementos comunes.
Socios Socios :: operator*(const Socios& otro) const
{
    Socios interseccin;

    for ( int i = 0; i < total_utilizados; i++) {
        if (otro.ExisteSocioPorId(vector_privado[i].GetIdSocio()))
            interseccin.Aniade(vector_privado[i]);
    }

    return interseccin;
}

// OPERADORES DE INCLUSIÓN/PERTENENCIA

// Versión 1: [Socios] && [Socios]
// Comprueba si el primer objeto Socios contiene todos los datos que están 
// en el segundo objeto Socios.
// Parámetros:
//      otro: Otro objeto Socios para verificar inclusión.
// Devuelve:
//      true si el segundo es subconjunto del primero, false en caso
//      contrario.
bool operator&&(const Socios & socios, const Socios & otro)
{
    return ((socios * otro) == otro);

}

// Versión 2: [Socios] && [Socio] 
// Comprueba si el objeto Socios contiene al dato Socio.
// Solo se compara el campo IdSocio.
// Parámetros:
//      socio: Objeto Socio para verificar pertenencia.
// Devuelve:
//      true si el socio está contenido en Socios, false en caso contrario.
bool operator&&(const Socios & socios, const Socio & socio)
{
    Socios socios_nuevo;
    socios_nuevo.Aniade(socio);

    //  return ((socios * socios_nuevo) == socios_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((socios * socios_nuevo).total_utilizados != 0);
}

// Versión 3: [Socio] && [Socios]
// Comprueba si el dato Socio está contenido en el objeto Socios.
// Solo se compara el campo IdSocio.
// Parámetros:
//      socio: Objeto Socio para verificar pertenencia.
//      socios: Objeto Socios donde buscar.
// Devuelve:
//      true si el socio está contenido en Socios, false en caso contrario.
bool operator && (const Socio & socio, const Socios & socios)
{
    Socios socios_nuevo;
    socios_nuevo.Aniade(socio);

    //  return ((socios * socios_nuevo) == socios_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((socios * socios_nuevo).total_utilizados != 0);
}


// Versión 4: [Socios] && [int]
// Comprueba si el objeto Socios contiene un dato Socio cuyo campo IdSocio
// coincide con el int dado.
// Parámetros:
//      id: Valor entero del IdSocio a buscar.
// Devuelve:
//      true si existe un socio con ese IdSocio, false en caso contrario.
bool operator && (const Socios & socios, const int id)
{
    Socio socio_nuevo;

    socio_nuevo.SetIdSocio(id);
    Socios socios_nuevo(socio_nuevo);

    //  return ((socios * socios_nuevo) == socios_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((socios * socios_nuevo).total_utilizados != 0);

}

// Versión 5: [int] && [Socios]
// Comprueba si el valor int dado coincide con el valor de algún
//campo IdSocio
// de un dato Socio del objeto Socios.
// Parámetros:
//      id: Valor entero del IdSocio a buscar.
//      socios: Objeto Socios donde buscar.
// Devuelve:
//      true si existe un socio con ese IdSocio, false en caso contrario.
bool operator&&(const int id, const Socios & socios)
{
    Socio socio_nuevo;

    socio_nuevo.SetIdSocio(id);
    Socios socios_nuevo(socio_nuevo);

    //  return ((socios * socios_nuevo) == socios_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((socios * socios_nuevo).total_utilizados != 0);

}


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
Socios operator + (const Socios & uno, const Socios& otro)
{
    Socios socios_nuevo = uno; // copia de la primera secuencia
    
    for (int pos = 0; pos < otro.total_utilizados; pos++)
        if (!(uno.ExisteSocioPorId(otro[pos + 1].GetIdSocio())))
            socios_nuevo.Aniade(otro.vector_privado[pos]);

    return socios_nuevo; 
}

// Versión 2: [Socios] + [Socio]
// Añade un dato Socio al final de una copia del objeto Socios.
// No se añadirá si su IdSocio ya existe en la colección.
// Parámetros:
//      socio: Objeto Socio a añadir.
// Devuelve:
//      Un nuevo objeto Socios con el socio añadido si procede.
Socios operator + (const Socios & socios, const Socio & socio)
{
    Socios nueva;
    nueva.Aniade(socio);

    return (socios + nueva); // Llama a la VERSION 1
}

// Versión 3: [Socio] + [Socios]
// Inserta el dato Socio al principio de una copia del objeto Socios.
// No se añadirá si su IdSocio ya existe en la colección.
// Parámetros:
//      socio: Objeto Socio a insertar.
//      socios: Objeto Socios donde insertar.
// Devuelve:
//      Un nuevo objeto Socios con el socio insertado si procede.
Socios operator + (const Socio & socio, const Socios & socios)
{
    Socios nueva;
    nueva.Aniade(socio);

    return (nueva + socio); // Llama a la VERSION 1
}

// OPERADORES COMBINADOS DE ADICIÓN

// Versión 1: [Socios] += [Socios]
// Todos los valores del objeto explícito se añaden (en el mismo orden)
// al objeto implícito. No se añadirá un Socio cuando el valor de su campo
// IdSocio ya se encuentra en el objeto implícito.
// Parámetros:
//      otro: Objeto Socios cuyos elementos se añadirán.
// Devuelve:
//      Referencia al objeto implícito modificado.
Socios & Socios :: operator += (const Socios& otro)
{
    return (*this) = (*this) + otro;
}

// Versión 2: [Socios] += [Socio]
// Añade un dato Socio al final del objeto implícito.
// No se añadirá si su IdSocio ya existe en la colección.
// Parámetros:
//      socio: Objeto Socio a añadir.
// Devuelve:
//      Referencia al objeto implícito modificado.
Socios & Socios :: operator+=(const Socio& socio)
{
    return (*this) = (*this) + socio;
}

// OPERADORES ARITMÉTICOS DE ELIMINACIÓN

// Versión 1: [Socios]- [Socios]
// Elimina de una copia del objeto implícito los datos Socio cuyo
// campo clave
// (IdSocio) esté presente en los datos Socio del objeto explícito.
// Parámetros:
//      otro: Objeto Socios cuyos IdSocio servirán para eliminar.
// Devuelve:
//      Un nuevo objeto Socios con los elementos eliminados si procede.
Socios Socios :: operator - (const Socios & otro) const
{
    Socios tmp(*this); // COpia del objeto implicito

    for (int pos = 1; pos <= otro.total_utilizados; pos++) {
        if(ExisteSocioPorId(otro[pos].GetIdSocio()))
            tmp.Elimina(tmp.PosSocioPorId(otro[pos].GetIdSocio()));
    }
    return (tmp);
}

// Versión 2: [Socios]- [Socio]
// Elimina de una copia del objeto Socios el dato Socio cuyo campo clave
// (IdSocio) sea igual al del valor incluido en el objeto Socio.
// Parámetros:
//      socio: Objeto Socio cuyo IdSocio servirá para eliminar.
// Devuelve:
//      Un nuevo objeto Socios con el elemento eliminado si procede.
Socios Socios :: operator - (const Socio & socio) const
{
    Socios resultado;
    resultado.Aniade(socio);

    return (*this) - resultado; // Llama a la VERSION 1
}

// Versión 3: [Socios]- [int]
// Elimina de una copia del objeto Socios el dato Socio cuyo campo clave
// (IdSocio) sea igual al int dado.
// Parámetros:
//      id: Valor entero del IdSocio a eliminar.
// Devuelve:
//      Un nuevo objeto Socios con el elemento eliminado si procede.
Socios Socios :: operator - (int id) const
{
    Socio socio_nuevo;
    socio_nuevo.SetIdSocio(id);

    Socios resultado(socio_nuevo);

    return (*this) - resultado; // Llama a la VERSION 1
}

// OPERADORES COMBINADOS DE ELIMINACIÓN

// Versión 1: [Socios]-= [Socios]
// Elimina del objeto implícito los datos Socio cuyo campo clave (IdSocio)
// coincida con algún dato Socio del objeto explícito.
// Parámetros:
//      otro: Objeto Socios cuyos IdSocio servirán para eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Socios & Socios :: operator -= (const Socios& otro)
{
    return (*this) = (*this) - otro;
}

// Versión 2: [Socios]-= [Socio]
// Elimina del objeto implícito el dato Socio cuyo campo clave (IdSocio)
// sea igual al valor dado.
// Parámetros:
//      socio: Objeto Socio cuyo IdSocio servirá para eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Socios & Socios :: operator -= (const Socio& socio)
{
    return (*this) = (*this) - socio;
}

// Versión 3: [Socios]-= [int]
// Elimina del objeto implícito el dato Socio cuyo campo clave (IdSocio)
// sea igual al int dado.
// Parámetros:
//      id: Valor entero del IdSocio a eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Socios & Socios :: operator -= (int id)
{
    return (*this) = (*this) - id;
}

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
istream & operator>>(istream & is, Socios & socios)
{
    socios.EliminaTodos(); // Limpiamos la coleccion antes de nada

    Socio socio;

    while (is >> socio) { // Lee cada socio del flujo
        socios.Aniade(socio); // Añade el socio a la colección
    }

    return is;
}

/************************************************************************/
// Operador de salida
// Escribe una serie de objetos Socio en un flujo de salida.
// Cada objeto Socio se escribe en una nueva línea.
// Parámetros:
//      os: Flujo de salida donde se escribirán los datos.
//      socios: Objeto Socios que contiene los datos a escribir.
// Devuelve:
//      El flujo de salida modificado.
ostream & operator<<(ostream & os, const Socios & socios)
{
    for (int i = 0; i < socios.total_utilizados; i++) {
        os << socios.vector_privado[i] << endl;
    }

    return os;
}

/************************************************************************/
// Método de escritura
// Guarda un dato Socios en un fichero de texto llamado nombre.
// Si la colección está vacía no se crea el fichero.
// La colección no se modifica.
void Socios::EscribirSocio(const string & nombre) const
{
    if (!(total_utilizados == 0)) {
        ofstream archivo(nombre);

        archivo << Configuracion::CABECERA_SOCIOS << endl;
        archivo << Configuracion::CAR_COMENTARIO << endl;
        archivo << Configuracion::CAR_COMENTARIO 
           << " Carreras registradas de la temporada " << Fecha().GetAnio() 
           << endl;
        archivo << Configuracion::CAR_COMENTARIO << " Fecha de actualización: " 
           << Fecha().ToString(true) << endl;
        archivo << Configuracion::CAR_COMENTARIO << endl;
        archivo << (*this); 
    }
}

/************************************************************************/
// Método de lectura
// Lee un dato Socios desde un fichero de texto llamado nombre.
// La colección siempre se modifica.
// Si contuviera algún dato, su contenido será sustituido por los datos leídos.
void Socios::LeerSocios(const string & nombre)
{
    EliminaTodos(); // Limpia la colección antes de leer

    ifstream fi(nombre);

    if(fi.is_open()) {
        LeeFlujoSocios(fi);

        fi.close();
    }
}


/************************************************************************/
// Lee de un flujo los datos "Socios". No libera memoria.
// Parámetros:
// - is, flujo de entrada.
// El flujo debe tener un formato correcto
void Socios :: LeeFlujoSocios (istream & is)
{
    string cad;

    getline(is, cad);

    // Se comprueba que el fichero cumpa CONDICIONES
    // y se eliminan los comentarios 
    if(cad == Configuracion::CABECERA_SOCIOS) {
        while(is.peek() == Configuracion::CAR_COMENTARIO) {
            getline(is,cad);
        }
        
        is >> (*this);
    }    
}