/************************************************************************/
/************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero: Circuitos.cpp
//
/************************************************************************/
/************************************************************************/

#include "Circuitos.h"
#include "Carreras.h"
#include <iostream>
#include <string>

using namespace std;

/***************************************************************************/
/***************************************************************************/
// Constructor sin argumentos
// Inicializa el número de casillas ocupadas a 0.
/***************************************************************************/
Circuitos::Circuitos(void) : total_utilizados(0) {}

/***************************************************************************/
/***************************************************************************/
// Constructor que recibe una Carreras
// Inicializa la secuencia de circuitos a partir de los datos de la
// secuencia de carreras.
// Parámetros:
// - sec_carerras: Carreras - La secuencia de carreras de la que
//   se extraerán los circuitos.
/***************************************************************************/
Circuitos::Circuitos(Carreras sec_carerras) 
    : total_utilizados(0)
{
    for (int i = 1; i <= sec_carerras.Usados(); i++) {
        int id_carrera = sec_carerras(i).GetIdCarrera();
        int id_circuito = sec_carerras(i).GetIdCircuito();

        if (id_carrera == id_circuito) {
            // Asignamos los valores al circuito en vector_privado
            vector_privado[total_utilizados].SetIdCircuito(id_circuito);
            
            vector_privado[total_utilizados].SetNombre(
                sec_carerras(i).GetNombre());

            vector_privado[total_utilizados].SetPrecio(
                sec_carerras(i).GetPrecio());

            total_utilizados++;
        }
    }   
}

/***************************************************************************/
/***************************************************************************/
// Devuelve el número de casillas ocupadas
/***************************************************************************/
int Circuitos::TotalUtilizados(void) const {
    return total_utilizados;
}

/***************************************************************************/
/***************************************************************************/
// Devuelve el número de casillas disponibles
/***************************************************************************/
int Circuitos::Capacidad(void) const {
    return TAMANIO;
}

/***************************************************************************/
/***************************************************************************/
// Añade un elemento ("nuevo") al vector.
// PRE: total_utilizados < TAMANIO
// La adición se realiza si hay alguna casilla disponible.
// El nuevo elemento se coloca al final del vector.
/***************************************************************************/
void Circuitos::Aniade(const Circuito& nuevo) {
    if (total_utilizados < TAMANIO) {
        vector_privado[total_utilizados] = nuevo;
        total_utilizados++;
    }
}

/***********************************************************************/
// Devuelve el circuito en la posición especificada.
// Parámetros:
// - pos: int - Posición del circuito a devolver (1-indexada).
// PRE: 1 <= pos <= TotalUtilizados()
// Devuelve: Circuito - El circuito en la posición especificada.
Circuito & Circuitos :: Elemento(const int pos)
{
    return vector_privado[pos - 1]; 
}

/************************************************************************/
// Sobrecargada const
const Circuito & Circuitos:: Elemento(const int pos) const
{
    return vector_privado[pos - 1];
}

/***************************************************************************/
/***************************************************************************/
// Elimina el contenido
/***************************************************************************/
void Circuitos::EliminaTodo(void) {
    total_utilizados = 0;
}

/***************************************************************************/
/***************************************************************************/
// Compone un string con todos los objetos Circuito que están
// almacenados en la secuencia y lo devuelve.
/***************************************************************************/
string Circuitos::ToString(void) const
{
    string cad;

    // Asegurarse de si hay circuitos
    if (total_utilizados > 0) {
        // Agregar el primer circuito
        cad += vector_privado[0].ToString(true);
    }

    // Agregar los demás circuitos
    for (int i = 1; i < total_utilizados; i++) {
        cad += "\n" + vector_privado[i].ToString(true);
    }

    return cad;
}


/***************************************************************************/
/***************************************************************************/
// Ordena los circuitos en la secuencia (por inserción),
// basado en el identificador del circuito (IdCircuito).
/***************************************************************************/
void Circuitos::Ordena() {
    for (int izda = 1; izda < total_utilizados; izda++) {
        Circuito min = vector_privado[izda];
        int i = izda - 1;

        while (i >= 0 && vector_privado[i].GetIdCircuito()
               > min.GetIdCircuito()) {
            vector_privado[i + 1] = vector_privado[i]; 
            i--;
        }
        vector_privado[i + 1] = min;
    }
}

/***************************************************************************/
/***************************************************************************/
// Comprueba si la secuencia está vacía.
// Devuelve: bool - true si está vacía, false en caso contrario.
/***************************************************************************/
bool Circuitos::EstaVacio() const {
    return total_utilizados == 0;
}

/***************************************************************************/
/***************************************************************************/
// Elimina el circuito en la posición especificada.
// Parámetros:
// - pos: int - Posición del circuito a eliminar (1-indexada).
// PRE: 1 <= pos <= TotalUtilizados()
/***************************************************************************/
void Circuitos::Elimina(int pos)
{
        for (int i = pos - 1; i < total_utilizados - 1; i++) {
            vector_privado[i] = vector_privado[i + 1];
        }
        total_utilizados--;
}

/***************************************************************************/
/***************************************************************************/
// Inserta un circuito en la posición especificada.
// Parámetros:
// - valor: Circuito - El circuito a insertar.
// - pos: int - Posición donde se insertará el circuito (1-indexada).
// PRE: 1 <= pos <= TotalUtilizados() + 1
// PRE: TotalUtilizados() < Capacidad()
/***************************************************************************/
void Circuitos::Inserta(const Circuito & valor, int pos)
{
        for (int i = total_utilizados; i >= pos; i--) {
            vector_privado[i] = vector_privado[i - 1];
        }
        vector_privado[pos - 1] = valor; 
        total_utilizados++;
}


/************************************************************************/
// Devuelve la posición de un dato Circuito, dado su IdCircuito.
// Parámetros:
//      el_IdCircuito, el identificador del circuito a buscar.
// Devuelve: la posición de la participación, o -1 si no está registrada.
int Circuitos :: PosCircuitoPorId(int el_IdCircuito) const
{
    bool encontrado = false;
    int pos_encontrado = -1;

    for (int i = 0; i < total_utilizados && !encontrado; i++) {
        if (vector_privado[i].GetIdCircuito() == el_IdCircuito) {
            encontrado = true;
            pos_encontrado = i + 1;
        }
    }

    return pos_encontrado;
}


/***************************************************************************/
/***************************************************************************/
// Devuelve un circuito dado su identificador.
// Parámetros:
// - id: int - Identificador del circuito a buscar.
// Devuelve: Circuito - El circuito correspondiente al identificador,
//          o un objeto "vacío" si no existe.
/***************************************************************************/
Circuito Circuitos::GetCircuitoPorId(int el_IdCircuito) const
{
    Circuito id_encontrado;
    int pos;

    pos = PosCircuitoPorId(el_IdCircuito);

    if (pos != -1)
    {
        id_encontrado = vector_privado[pos - 1];
    }

    // Devolvemos id_encontrado, que será un objeto vacío si no se encontró
    return id_encontrado; 
}

/***********************************************************************/
// Devuelve true si existe un Circuito con un Id que recibe como parámetro
//la funcion. Si no hay Circuito con dicho Id,
// devuelve false
bool Circuitos :: ExisteCircuitoPorId(int el_IdCircuito) const
{
    bool existe = false;
    int pos;

    pos = PosCircuitoPorId(el_IdCircuito);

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
Circuito & Circuitos :: operator[](int pos)
{
    return Elemento(pos);
}

// Versión constante del operador [].
const Circuito & Circuitos :: operator[](int pos) const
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
Circuito & Circuitos :: operator()(int pos)
{
    return Elemento(pos);
}

// Versión constante del operador ().
const Circuito & Circuitos :: operator()(int pos) const
{
    return Elemento(pos);
}

// OPERADORES LÓGICOS

// Compara si dos objetos Circuitos son iguales.
// Dos objetos Circuitos son iguales si contienen el mismo número de objetos y
// con los mismos IdCircuito (sin importar el orden).
// Parámetros:
//      otro: Otro objeto Circuitos para comparar.
// Devuelve:
//      true si son iguales, false en caso contrario.
bool Circuitos :: operator==(const Circuitos& otro) const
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

// Compara si dos objetos Circuitos son diferentes.
// Parámetros:
//      otro: Otro objeto Circuitos para comparar.
// Devuelve:
//      true si son diferentes, false en caso contrario.
bool Circuitos :: operator!=(const Circuitos& otro) const
{
    return !((*this) == otro);
}

// Compara si el primer objeto Circuitos tiene más elementos que el segundo.
// Parámetros:
//      otro: Otro objeto Circuitos para comparar.
// Devuelve:
//      true si el primero tiene más elementos, false en caso contrario.
bool Circuitos :: operator>(const Circuitos& otro) const
{
    return total_utilizados > otro.total_utilizados;
}

// Compara si el primer objeto Circuitos tiene más o igual elementos que
// el segundo.
// Parámetros:
//      otro: Otro objeto Circuitos para comparar.
// Devuelve:
//      true si el primero tiene más o igual elementos, false en caso
// contrario.
bool Circuitos :: operator>=(const Circuitos& otro) const
{
     return (((*this) > otro) || ((*this) == otro));
}

// Compara si el primer objeto Circuitos tiene menos elementos que el segundo.
// Parámetros:
//      otro: Otro objeto Circuitos para comparar.
// Devuelve:
//      true si el primero tiene menos elementos, false en caso contrario.
bool Circuitos :: operator<(const Circuitos& otro) const
{
    return (!(((*this) > otro) || ((*this) == otro)));
}

// Compara si el primer objeto Circuitos tiene menos o igual elementos
// que el segundo.
// Parámetros:
//      otro: Otro objeto Circuitos para comparar.
// Devuelve:
//      true si el primero tiene menos o igual elementos, false en
// caso contrario.
bool Circuitos :: operator<=(const Circuitos& otro) const
{
    return (((*this) < otro) || ((*this) == otro));
}

// Implementa la intersección matemática.
// Devuelve un nuevo objeto Circuitos que contiene todos los datos
// Circuito comunes
// entre los dos operandos Circuitos. No modifica ningún operando.
// Para la comparación considera únicamente el campo IdCircuito.
// Parámetros:
//      otro: Otro objeto Circuitos para realizar la intersección.
// Devuelve:
//      Un nuevo objeto Circuitos con los elementos comunes.
Circuitos Circuitos :: operator*(const Circuitos& otro) const
{
    Circuitos interseccin;

    for( int i = 0; i < total_utilizados; i++)
        if (otro.ExisteCircuitoPorId(vector_privado[i].GetIdCircuito()))

            interseccin.Aniade(vector_privado[i]);

    return interseccin;
}

// OPERADORES DE INCLUSIÓN/PERTENENCIA

// Versión 1: [Circuitos] && [Circuitos]
// Comprueba si el primer objeto Circuitos contiene todos los datos que están 
// en el segundo objeto Circuitos.
// Parámetros:
//      otro: Otro objeto Circuitos para verificar inclusión.
// Devuelve:
//      true si el segundo es subconjunto del primero, false en caso
//      contrario.
bool operator&&(const Circuitos & circuitos, const Circuitos & otro)
{
    return ((circuitos * otro) == otro);

}

// Versión 2: [Circuitos] && [Circuito] 
// Comprueba si el objeto Circuitos contiene al dato Circuito.
// Solo se compara el campo IdCircuito.
// Parámetros:
//      circuito: Objeto Circuito para verificar pertenencia.
// Devuelve:
//      true si el circuito está contenido en Circuitos, false en caso
//      contrario.
bool operator&&(const Circuitos & circuitos, const Circuito & circuito)
{
    Circuitos circuitos_nuevo;
    circuitos_nuevo.Aniade(circuito);

    //  return ((circuitos * circuitos_nuevo) == circuitos_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((circuitos * circuitos_nuevo).total_utilizados != 0);
}

// Versión 3: [Circuito] && [Circuitos]
// Comprueba si el dato Circuito está contenido en el objeto Circuitos.
// Solo se compara el campo IdCircuito.
// Parámetros:
//      circuito: Objeto Circuito para verificar pertenencia.
//      circuitos: Objeto Circuitos donde buscar.
// Devuelve:
//      true si el circuito está contenido en Circuitos, false en caso
//      contrario.
bool operator && (const Circuito & circuito, const Circuitos & circuitos)
{
    Circuitos circuitos_nuevo;
    circuitos_nuevo.Aniade(circuito);

    //  return ((circuitos * circuitos_nuevo) == circuitos_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((circuitos * circuitos_nuevo).total_utilizados != 0);
}


// Versión 4: [Circuitos] && [int]
// Comprueba si el objeto Circuitos contiene un dato Circuito cuyo 
// campo IdCircuito coincide con el int dado.
// Parámetros:
//      id: Valor entero del IdCircuito a buscar.
// Devuelve:
//      true si existe un circuito con ese IdCircuito, false en caso contrario.
bool operator && (const Circuitos & circuitos, const int id)
{
    Circuito circuito_nuevo;

    circuito_nuevo.SetIdCircuito(id);
    Circuitos circuitos_nuevo;
    circuitos_nuevo.Aniade(circuito_nuevo);

    //  return ((circuitos * circuitos_nuevo) == circuitos_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((circuitos * circuitos_nuevo).total_utilizados != 0);

}

// Versión 5: [int] && [Circuitos]
// Comprueba si el valor int dado coincide con el valor de algún
//campo IdCircuito
// de un dato Circuito del objeto Circuitos.
// Parámetros:
//      id: Valor entero del IdCircuito a buscar.
//      circuitos: Objeto Circuitos donde buscar.
// Devuelve:
//      true si existe un circuito con ese IdCircuito, false en caso contrario.
bool operator&&(const int id, const Circuitos & circuitos)
{
    Circuito circuito_nuevo;

    circuito_nuevo.SetIdCircuito(id);
    Circuitos circuitos_nuevo;
    circuitos_nuevo.Aniade(circuito_nuevo);


    //  return ((circuitos * circuitos_nuevo) == circuitos_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((circuitos * circuitos_nuevo).total_utilizados != 0);

}


// OPERADORES ARITMÉTICOS DE ADICIÓN

// Versión 1: [Circuitos] + [Circuitos]
// Concatena dos datos Circuitos en uno nuevo.
// Los valores del segundo (operando de la derecha) se añaden
// (en el mismo orden)
// en una copia del primero. No se añadirá un objeto Circuito si su IdCircuito
// ya existe.
// Parámetros:
//      otro: Objeto Circuitos a concatenar.
// Devuelve:
//      Un nuevo objeto Circuitos con la unión de ambos.
Circuitos operator + (const Circuitos & uno, const Circuitos& otro)
{
    Circuitos circuitos_nuevo = uno; // copia de la primera secuencia
    
    for (int pos = 1; pos<otro.total_utilizados; pos++) {
        if (!(uno.ExisteCircuitoPorId(otro[pos + 1].GetIdCircuito())))
        circuitos_nuevo.Aniade(otro.vector_privado[pos]);
    }

    return circuitos_nuevo;
}

// Versión 2: [Circuitos] + [Circuito]
// Añade un dato Circuito al final de una copia del objeto Circuitos.
// No se añadirá si su IdCircuito ya existe en la colección.
// Parámetros:
//      circuito: Objeto Circuito a añadir.
// Devuelve:
//      Un nuevo objeto Circuitos con el circuito añadido si procede.
Circuitos operator + (const Circuitos & circuitos, const Circuito & circuito)
{
    Circuitos nueva;
    nueva.Aniade(circuito);

    return (circuitos + nueva); // Llama a la VERSION 1
}

// Versión 3: [Circuito] + [Circuitos]
// Inserta el dato Circuito al principio de una copia del objeto Circuitos.
// No se añadirá si su IdCircuito ya existe en la colección.
// Parámetros:
//      circuito: Objeto Circuito a insertar.
//      circuitos: Objeto Circuitos donde insertar.
// Devuelve:
//      Un nuevo objeto Circuitos con el circuito insertado si procede.
Circuitos operator + (const Circuito & circuito, const Circuitos & circuitos)
{
    Circuitos nueva;
    nueva.Aniade(circuito);

    return (nueva + circuito); // Llama a la VERSION 1
}

// OPERADORES COMBINADOS DE ADICIÓN

// Versión 1: [Circuitos] += [Circuitos]
// Todos los valores del objeto explícito se añaden (en el mismo orden)
// al objeto implícito. No se añadirá un Circuito cuando el valor de su campo
// IdCircuito ya se encuentra en el objeto implícito.
// Parámetros:
//      otro: Objeto Circuitos cuyos elementos se añadirán.
// Devuelve:
//      Referencia al objeto implícito modificado.
Circuitos & Circuitos :: operator += (const Circuitos& otro)
{
    return (*this) = (*this) + otro;
}

// Versión 2: [Circuitos] += [Circuito]
// Añade un dato Circuito al final del objeto implícito.
// No se añadirá si su IdCircuito ya existe en la colección.
// Parámetros:
//      circuito: Objeto Circuito a añadir.
// Devuelve:
//      Referencia al objeto implícito modificado.
Circuitos & Circuitos :: operator+=(const Circuito& circuito)
{
    return (*this) = (*this) + circuito;
}

// OPERADORES ARITMÉTICOS DE ELIMINACIÓN

// Versión 1: [Circuitos]- [Circuitos]
// Elimina de una copia del objeto implícito los datos Circuito cuyo
// campo clave
// (IdCircuito) esté presente en los datos Circuito del objeto explícito.
// Parámetros:
//      otro: Objeto Circuitos cuyos IdCircuito servirán para eliminar.
// Devuelve:
//      Un nuevo objeto Circuitos con los elementos eliminados si procede.
Circuitos Circuitos :: operator - (const Circuitos & otro) const
{
    Circuitos tmp(*this); // COpia del objeto implicito

    for (int pos = 1; pos <= otro.total_utilizados; pos++) {
        if(ExisteCircuitoPorId(otro[pos].GetIdCircuito()))
            tmp.Elimina(tmp.PosCircuitoPorId(otro[pos].GetIdCircuito()));
    }
    return (tmp);
}

// Versión 2: [Circuitos]- [Circuito]
// Elimina de una copia del objeto Circuitos el dato Circuito cuyo campo clave
// (IdCircuito) sea igual al del valor incluido en el objeto Circuito.
// Parámetros:
//      circuito: Objeto Circuito cuyo IdCircuito servirá para eliminar.
// Devuelve:
//      Un nuevo objeto Circuitos con el elemento eliminado si procede.
Circuitos Circuitos :: operator - (const Circuito & circuito) const
{
    Circuitos resultado;
    resultado.Aniade(circuito);

    return (*this) - resultado; // Llama a la VERSION 1
}

// Versión 3: [Circuitos]- [int]
// Elimina de una copia del objeto Circuitos el dato Circuito cuyo campo clave
// (IdCircuito) sea igual al int dado.
// Parámetros:
//      id: Valor entero del IdCircuito a eliminar.
// Devuelve:
//      Un nuevo objeto Circuitos con el elemento eliminado si procede.
Circuitos Circuitos :: operator - (int id) const
{
    Circuito circuito_nuevo;

    circuito_nuevo.SetIdCircuito(id);
    Circuitos resultado;
    resultado.Aniade(circuito_nuevo);

    return (*this) - resultado; // Llama a la VERSION 1
}

// OPERADORES COMBINADOS DE ELIMINACIÓN

// Versión 1: [Circuitos]-= [Circuitos]
// Elimina del objeto implícito los datos Circuito cuyo campo clave (IdCircuito)
// coincida con algún dato Circuito del objeto explícito.
// Parámetros:
//      otro: Objeto Circuitos cuyos IdCircuito servirán para eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Circuitos & Circuitos :: operator -= (const Circuitos& otro)
{
    return (*this) = (*this) - otro;
}

// Versión 2: [Circuitos]-= [Circuito]
// Elimina del objeto implícito el dato Circuito cuyo campo clave (IdCircuito)
// sea igual al valor dado.
// Parámetros:
//      circuito: Objeto Circuito cuyo IdCircuito servirá para eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Circuitos & Circuitos :: operator -= (const Circuito& circuito)
{
    return (*this) = (*this) - circuito;
}

// Versión 3: [Circuitos]-= [int]
// Elimina del objeto implícito el dato Circuito cuyo campo clave (IdCircuito)
// sea igual al int dado.
// Parámetros:
//      id: Valor entero del IdCircuito a eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Circuitos & Circuitos :: operator -= (int id)
{
    return (*this) = (*this) - id;
}