/************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero: Participaciones.cpp
//
/************************************************************************/

#include <Fecha.h>
#include "Participaciones.h"
#include <fstream>
#include <sstream>
#include <Configuracion.h>

/************************************************************************/
// Operador de asignación.
// Parámetros:
//      otro, el objeto Participaciones que se va a copiar.
// Devuelve: una referencia al objeto actual.
// POST: Se copian los datos del objeto "otro" al objeto actual,
//       liberando primero la memoria ocupada por el objeto actual.
Participaciones& Participaciones::operator=(const Participaciones& otro)
{
    if (this != &otro) {
        LiberarMemoria();

        ReservarMemoria(otro.capacidad);

        CopiarDatos(otro);
    }
    return *this;
}

/************************************************************************/
// Constructor por defecto
// Se crea un objeto vacio
Participaciones::Participaciones() 
    : las_participaciones(nullptr), usados(0), capacidad(0) {} 

/************************************************************************/
// Constructor con/sin argumentos.
// Parámetros:
//      capacidad_inicial, capacidad inicial de la colección.
// Devuelve: un objeto de la clase Participaciones.
// PRE: 1 <= capacidad o nada
// POST: Casillas usadas == 0
// Casillas reservadas == "capacidad_inicial"
Participaciones::Participaciones(int capacidad_inicial)
{
    ReservarMemoria(capacidad_inicial);
}

/************************************************************************/
// Constructor de copia.
// Parámetros:
//      otro, la colección de la que se copiarán los valores.
// Devuelve: un objeto de la clase Participaciones.
Participaciones::Participaciones(const Participaciones & otro)
{
    ReservarMemoria(otro.capacidad);
    CopiarDatos(otro);
}

/************************************************************************/
// Constructor para un objeto Participaciones a partir de un fichero
Participaciones::Participaciones(const string & nombre)
{
    ifstream fi(nombre);

    if(fi.is_open()) {
        LeeFlujoParticipaciones(fi);

        fi.close();
    }
}

/************************************************************************/
// Destructor.
// Libera la memoria ocupada por la colección.
Participaciones::~Participaciones()
{
    LiberarMemoria();
}

/************************************************************************/
// Devuelve el número de elementos usados en la colección.
// Parámetros: (no hay parámetros).
// Devuelve: el número de elementos usados.
int Participaciones::Usados() const
{
    return usados;
}

/************************************************************************/
// Devuelve la capacidad total de la colección.
// Parámetros: (no hay parámetros).
// Devuelve: la capacidad total de la colección.
int Participaciones::Capacidad() const
{
    return capacidad;
}

/************************************************************************/
// Consulta si la colección está vacía.
// Parámetros: (no hay parámetros).
// Devuelve: true si la colección está vacía, false en caso contrario.
bool Participaciones::EstaVacio() const
{
    return (las_participaciones == nullptr);
}

/************************************************************************/
// Elimina todos los valores de la colección.
// Parámetros: (no hay parámetros).
// Devuelve: (no devuelve nada).
// POST: EstaVacio() == true
// POST: Capacidad() == TAM_BLOQUE
void Participaciones::EliminaTodos()
{
    LiberarMemoria();
    ReservarMemoria(TAM_BLOQUE);
}

/************************************************************************/
// Añade un valor al vector dinámico.
// El nuevo elemento se coloca al final del vector.
// Parámetros:
//      valor, el valor que se añade a la colección.
// NOTA: Si no hay espacio libre, se pide espacio adicional.
void Participaciones::Aniade(const Participacion & valor)
{
    if (usados >= capacidad) {
        Redimensiona();
    }

    las_participaciones[usados] = valor;
    usados++;
}

/************************************************************************/
// Inserta un valor en una posición específica.
// Parámetros:
//      valor, el valor que se añade a la colección.
//      pos, la posición donde se insertará el valor.
// PRE: 1 <= pos <= Usados() + 1
void Participaciones::Inserta(const Participacion & valor, int pos)
{
    if (usados >= capacidad) {
        Redimensiona();
    }

    // Algoritmo de insercion
    for (int i = usados; i >= pos; i--) {
        las_participaciones[i] = las_participaciones[i - 1];
    }
    las_participaciones[pos - 1] = valor;

    usados++;
}

/************************************************************************/
// Elimina un valor en una posición específica.
// Parámetros:
//      pos, la posición del valor a eliminar.
// PRE: 1 <= pos <= Usados()
void Participaciones::Elimina(int pos)
{
    for (int i = pos - 1; i < usados - 1; i++) {
        las_participaciones[i] = las_participaciones[i + 1];
    }
    usados--;
}

/************************************************************************/
// Devuelve una referencia al elemento de la posición "pos".
// Parámetros:
//      pos, posición del elemento a devolver.
// PRE: 1 <= pos <= Usados()
// Devuelve: una referencia al elemento en la posición especificada.
Participacion & Participaciones::Elemento(const int pos)
{
    return las_participaciones[pos - 1]; 
}

/************************************************************************/
// Sobrecargada const
const Participacion & Participaciones::Elemento(const int pos) const
{
    return las_participaciones[pos - 1];
}

/************************************************************************/
// Devuelve la posición de un dato Participacion, dado su IdSocio e IdCarrera.
// Parámetros:
//      el_IdSocio, el identificador del socio cuya participación se busca.
//      el_IdCarrera, el identificador de la
//      participacion cuya participación se busca.
// Devuelve: la posición de la participación, o -1 si no está registrada.
int Participaciones::PosParticipacionPorId(int el_IdSocio,
                                          int el_IdCarrera) const
{
    bool encontrado = false;
    int pos_encontrado = -1;

    for (int i = 0; i < usados && !encontrado; i++) {
        if (las_participaciones[i].GetIdCarrera() == el_IdCarrera &&
            las_participaciones[i].GetIdSocio() == el_IdSocio) {
            encontrado = true;
            pos_encontrado = i + 1;
        }
    }
    
    return pos_encontrado;
}

/************************************************************************/
// Devuelve la posición de un dato Participacion, dado su IdSocio e IdCarrera.
// Parámetros:
//      el_IdSocio, el identificador del socio cuya participación se busca.
//      el_IdCarrera, el identificador de la
//      participacion cuya participación se busca.
// Devuelve: la posición de la participación, o -1 si no está registrada.
int Participaciones::ExisteParticipacionPorId(int el_IdSocio,
                                          int el_IdCarrera) const
{
    bool encontrado = false;

    for (int i = 0; i < usados && !encontrado; i++) {
        if (las_participaciones[i].GetIdCarrera() == el_IdCarrera &&
            las_participaciones[i].GetIdSocio() == el_IdSocio) {
            encontrado = true;
        }
    }
    
    return encontrado;
}

/************************************************************************/
// Devuelve un objeto Participacion, dado su IdSocio e IdCarrera.
// Parámetros:
//      el_IdSocio, el identificador del socio cuya participación se busca.
//      el_IdCarrera, el identificador de la participacion cuya participación se
//      busca.
// Devuelve: un objeto Participacion correspondiente a los identificadores,
//           o un objeto vacío si no está registrado.
Participacion Participaciones::GetParticipacionPorId(int el_IdSocio,
                                                     int el_IdCarrera) const
{
    Participacion id_encontrado;
    int pos;

    pos = PosParticipacionPorId(el_IdSocio, el_IdCarrera);

    if (pos != -1)
    {
        id_encontrado = las_participaciones[pos - 1];
    }

    // Retorna id_encontrado, que será un objeto vacío si no se encontró
    return id_encontrado; 
}

/************************************************************************/
// Serializa la colección.
// Parámetros:
//      titulo, título opcional para la serialización.
// Devuelve: un string que representa la colección.
string Participaciones::ToString(const string titulo) const
{
    // Agrega el título a resultado
    string resultado = titulo + "\n";

    for (int i = 0; i < usados; i++) {
        // Llama al método ToString de Participacion
        resultado += las_participaciones[i].ToString();
    }

    return resultado;
}

// OPERADORES DE ACCESO

// Accede (lectura/escritura) a un elemento de la colección dada su
// posición.
// Las posiciones se numeran desde 1.
// Parámetros:
//      pos: Posición del elemento a acceder (desde 1).
// Devuelve:
//      Referencia al elemento en la posición indicada.
Participacion & Participaciones :: operator[](int pos)
{
    return Elemento(pos);
}

// Versión constante del operador [].
const Participacion & Participaciones :: operator[](int pos) const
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
Participacion & Participaciones :: operator()(int pos)
{
    return Elemento(pos);
}

// Versión constante del operador ().
const Participacion & Participaciones :: operator()(int pos) const
{
    return Elemento(pos);
}

// OPERADORES LÓGICOS

// Compara si dos objetos Participaciones son iguales.
// Dos objetos Participaciones son iguales si contienen el mismo número de
// objetos y
// con los mismos IdSocio (sin importar el orden).
// Parámetros:
//      otro: Otro objeto Participaciones para comparar.
// Devuelve:
//      true si son iguales, false en caso contrario.
bool Participaciones :: operator==(const Participaciones& otro) const
{
    bool iguales;
    iguales = usados == otro.usados;

    if (iguales) {
        for (int i = 1; i <= usados && iguales; i++)
            if (las_participaciones[i] == otro.las_participaciones[i])
                iguales = true;
    }
    return iguales;
}

// Compara si dos objetos Participaciones son diferentes.
// Parámetros:
//      otro: Otro objeto Participaciones para comparar.
// Devuelve:
//      true si son diferentes, false en caso contrario.
bool Participaciones :: operator!=(const Participaciones& otro) const
{
    return !((*this) == otro);
}

// Compara si el primer objeto Participaciones tiene más elementos que el
// segundo.
// Parámetros:
//      otro: Otro objeto Participaciones para comparar.
// Devuelve:
//      true si el primero tiene más elementos, false en caso contrario.
bool Participaciones :: operator>(const Participaciones& otro) const
{
    return usados > otro.usados;
}

// Compara si el primer objeto Participaciones tiene más o igual elementos que
// el segundo.
// Parámetros:
//      otro: Otro objeto Participaciones para comparar.
// Devuelve:
//      true si el primero tiene más o igual elementos, false en caso
// contrario.
bool Participaciones :: operator>=(const Participaciones& otro) const
{
     return (((*this) > otro) || ((*this) == otro));
}

// Compara si el primer objeto Participaciones tiene menos elementos que el
// segundo.
// Parámetros:
//      otro: Otro objeto Participaciones para comparar.
// Devuelve:
//      true si el primero tiene menos elementos, false en caso contrario.
bool Participaciones :: operator<(const Participaciones& otro) const
{
    return (!(((*this) > otro) || ((*this) == otro)));
}

// Compara si el primer objeto Participaciones tiene menos o igual elementos
// que el segundo.
// Parámetros:
//      otro: Otro objeto Participaciones para comparar.
// Devuelve:
//      true si el primero tiene menos o igual elementos, false en
// caso contrario.
bool Participaciones :: operator<=(const Participaciones& otro) const
{
    return (((*this) < otro) || ((*this) == otro));
}

// Implementa la intersección matemática.
// Devuelve un nuevo objeto Participaciones que contiene todos los datos
// Participacion comunes
// entre los dos operandos Participaciones. No modifica ningún operando.
// Para la comparación considera únicamente el campo IdSocio.
// Parámetros:
//      otro: Otro objeto Participaciones para realizar la intersección.
// Devuelve:
//      Un nuevo objeto Participaciones con los elementos comunes.
Participaciones Participaciones :: operator*(const Participaciones& otro) const
{
    Participaciones interseccin;

    for( int i = 0; i < usados; i++)
        if (otro.ExisteParticipacionPorId(las_participaciones[i].GetIdSocio(),
                                        las_participaciones[i].GetIdCarrera()))

            interseccin.Aniade(las_participaciones[i]);

    return interseccin;
}

// OPERADORES DE INCLUSIÓN/PERTENENCIA

// Versión 1: [Participaciones] && [Participaciones]
// Comprueba si el primer objeto Participaciones contiene todos los datos
// que están en el segundo objeto Participaciones.
// Parámetros:
//      otro: Otro objeto Participaciones para verificar inclusión.
// Devuelve:
//      true si el segundo es subconjunto del primero, false en caso
//      contrario.
bool operator&&(const Participaciones & participaciones,
                const Participaciones & otro)
{
    return ((participaciones * otro) == otro);

}

// Versión 2: [Participaciones] && [Participacion] 
// Comprueba si el objeto Participaciones contiene al dato Participacion.
// Solo se compara el campo IdSocio.
// Parámetros:
//      participacion: Objeto Participacion para verificar pertenencia.
// Devuelve:
//      true si el participacion está contenido en Participaciones,
//      false en caso contrario.
bool operator&&(const Participaciones & participaciones,
                const Participacion & participacion)
{
    Participaciones participaciones_nueva;
    participaciones_nueva.Aniade(participacion);

    // return ((participaciones * participaciones_nueva)
    //        == participaciones_nueva);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((participaciones * participaciones_nueva).usados != 0);
}

// Versión 3: [Participacion] && [Participaciones]
// Comprueba si el dato Participacion está contenido en el objeto
// Participaciones.
// Solo se compara el campo IdSocio.
// Parámetros:
//      participacion: Objeto Participacion para verificar pertenencia.
//      participaciones: Objeto Participaciones donde buscar.
// Devuelve:
//      true si el participacion está contenido en Participaciones,
//      false en caso contrario.
bool operator && (const Participacion & participacion,
                  const Participaciones & participaciones)
{
    Participaciones participaciones_nueva;
    participaciones_nueva.Aniade(participacion);

    // return ((participaciones * participaciones_nueva)
    //        == participaciones_nueva);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((participaciones * participaciones_nueva).usados != 0);
}


// Versión 4: [Participaciones] && [int]
// Comprueba si el objeto Participaciones contiene un dato Participacion
// cuyo campo IdSocio
// coincide con el int dado.
// Parámetros:
//      id: Valor entero del IdSocio a buscar.
// Devuelve:
//      true si existe un participacion con ese IdSocio,
//      false en caso contrario.
bool operator && (const Participaciones & participaciones, const int id)
{
    Participacion participacion_nueva;
    participacion_nueva.SetIdCarrera(id);

    Participaciones participaciones_nueva;
    participaciones_nueva.Aniade(participacion_nueva);

    // return ((participaciones * participaciones_nueva)
    //        == participaciones_nueva);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((participaciones * participaciones_nueva).usados != 0);

}

// Versión 5: [int] && [Participaciones]
// Comprueba si el valor int dado coincide con el valor de algún
//campo IdSocio
// de un dato Participacion del objeto Participaciones.
// Parámetros:
//      id: Valor entero del IdSocio a buscar.
//      participaciones: Objeto Participaciones donde buscar.
// Devuelve:
//      true si existe un participacion con ese IdSocio,
//      false en caso contrario.
bool operator&&(const int id, const Participaciones & participaciones)
{
    Participacion participacion_nueva;
    participacion_nueva.SetIdCarrera(id);

    Participaciones participaciones_nueva;
    participaciones_nueva.Aniade(participacion_nueva);

    // return ((participaciones * participaciones_nueva)
    //        == participaciones_nueva);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==
    return ((participaciones * participaciones_nueva).usados != 0);

}


// OPERADORES ARITMÉTICOS DE ADICIÓN

// Versión 1: [Participaciones] + [Participaciones]
// Concatena dos datos Participaciones en uno nuevo.
// Los valores del segundo (operando de la derecha) se añaden
// (en el mismo orden)
// en una copia del primero. No se añadirá un objeto Participacion si su IdSocio
// ya existe.
// Parámetros:
//      otro: Objeto Participaciones a concatenar.
// Devuelve:
//      Un nuevo objeto Participaciones con la unión de ambos.
Participaciones operator + (const Participaciones & uno,
                            const Participaciones& otro)
{
    Participaciones participaciones_nueva = uno; //copia de la primera secuencia
    
    for (int pos = 0; pos<otro.usados; pos++) {
        if (!(uno.ExisteParticipacionPorId(otro[pos + 1].GetIdSocio(),
            otro[pos + 1].GetIdCarrera())))
        participaciones_nueva.Aniade(otro.las_participaciones[pos]);
    }

    return participaciones_nueva;
}

// Versión 2: [Participaciones] + [Participacion]
// Añade un dato Participacion al final de una copia del objeto Participaciones.
// No se añadirá si su IdSocio ya existe en la colección.
// Parámetros:
//      participacion: Objeto Participacion a añadir.
// Devuelve:
//      Un nuevo objeto Participaciones con el participacion añadido si procede.
Participaciones operator + (const Participaciones & participaciones,
                            const Participacion & participacion)
{
    Participaciones nueva;
    nueva.Aniade(participacion);

    return (participaciones + nueva); // Llama a la VERSION 1
}

// Versión 3: [Participacion] + [Participaciones]
// Inserta el dato Participacion al principio de una copia del
// objeto Participaciones.
// No se añadirá si su IdSocio ya existe en la colección.
// Parámetros:
//      participacion: Objeto Participacion a insertar.
//      participaciones: Objeto Participaciones donde insertar.
// Devuelve:
//      Un nuevo objeto Participaciones con el participacion insertado
//      si procede.
Participaciones operator + (const Participacion & participacion,
                            const Participaciones & participaciones)
{
    Participaciones nueva;
    nueva.Aniade(participacion);

    return (nueva + participacion); // Llama a la VERSION 1
}

// OPERADORES COMBINADOS DE ADICIÓN

// Versión 1: [Participaciones] += [Participaciones]
// Todos los valores del objeto explícito se añaden (en el mismo orden)
// al objeto implícito. No se añadirá un Participacion cuando el valor
// de su campo
// IdSocio ya se encuentra en el objeto implícito.
// Parámetros:
//      otro: Objeto Participaciones cuyos elementos se añadirán.
// Devuelve:
//      Referencia al objeto implícito modificado.
Participaciones & Participaciones :: operator += (const Participaciones& otro)
{
    return (*this) = (*this) + otro;
}

// Versión 2: [Participaciones] += [Participacion]
// Añade un dato Participacion al final del objeto implícito.
// No se añadirá si su IdSocio ya existe en la colección.
// Parámetros:
//      participacion: Objeto Participacion a añadir.
// Devuelve:
//      Referencia al objeto implícito modificado.
Participaciones & Participaciones :: operator+=(const Participacion&
                                                participacion)
{
    return (*this) = (*this) + participacion;
}

// OPERADORES ARITMÉTICOS DE ELIMINACIÓN

// Versión 1: [Participaciones]- [Participaciones]
// Elimina de una copia del objeto implícito los datos Participacion cuyo
// campo clave
// (IdSocio) esté presente en los datos Participacion del objeto explícito.
// Parámetros:
//      otro: Objeto Participaciones cuyos IdSocio servirán para eliminar.
// Devuelve:
//      Un nuevo objeto Participaciones con los elementos eliminados si procede.
Participaciones Participaciones :: operator - (const Participaciones &
                                               otro) const
{
    Participaciones tmp(*this); // COpia del objeto implicito

    for (int pos = 1; pos <= otro.usados; pos++) {
        if(ExisteParticipacionPorId(otro[pos].GetIdSocio(),
                                    otro[pos].GetIdCarrera())) {

            tmp.Elimina(tmp.PosParticipacionPorId(otro[pos].GetIdSocio(),
                                                  otro[pos].GetIdCarrera()));
        }
    }

    return (tmp);
}

// Versión 2: [Participaciones]- [Participacion]
// Elimina de una copia del objeto Participaciones el dato Participacion
// cuyo campo clave
// (IdSocio) sea igual al del valor incluido en el objeto Participacion.
// Parámetros:
//      participacion: Objeto Participacion cuyo IdSocio servirá para eliminar.
// Devuelve:
//      Un nuevo objeto Participaciones con el elemento eliminado si procede.
Participaciones Participaciones :: operator - (const Participacion &
                                               participacion) const
{
    Participaciones resultado;
    resultado.Aniade(participacion);

    return (*this) - resultado; // Llama a la VERSION 1
}

// Versión 3: [Participaciones]- [int]
// Elimina de una copia del objeto Participaciones el dato Participacion
// cuyo campo clave
// (IdSocio) sea igual al int dado.
// Parámetros:
//      id: Valor entero del IdSocio a eliminar.
// Devuelve:
//      Un nuevo objeto Participaciones con el elemento eliminado si procede.
Participaciones Participaciones :: operator - (int id) const
{
    Participacion participacion_nueva;
    participacion_nueva.SetIdCarrera(id);

    Participaciones resultado;
    resultado.Aniade(participacion_nueva);

    return (*this) - resultado; // Llama a la VERSION 1
}

// OPERADORES COMBINADOS DE ELIMINACIÓN

// Versión 1: [Participaciones]-= [Participaciones]
// Elimina del objeto implícito los datos Participacion cuyo
// campo clave (IdSocio)
// coincida con algún dato Participacion del objeto explícito.
// Parámetros:
//      otro: Objeto Participaciones cuyos IdSocio servirán para eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Participaciones & Participaciones :: operator -= (const Participaciones& otro)
{
    return (*this) = (*this) - otro;
}

// Versión 2: [Participaciones]-= [Participacion]
// Elimina del objeto implícito el dato Participacion cuyo campo
// clave (IdSocio)
// sea igual al valor dado.
// Parámetros:
//      participacion: Objeto Participacion cuyo IdSocio servirá para eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Participaciones & Participaciones :: operator -= (const Participacion&
                                                  participacion)
{
    return (*this) = (*this) - participacion;
}

// Versión 3: [Participaciones]-= [int]
// Elimina del objeto implícito el dato Participacion cuyo campo clave (IdSocio)
// sea igual al int dado.
// Parámetros:
//      id: Valor entero del IdSocio a eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Participaciones & Participaciones :: operator -= (int id)
{
    return (*this) = (*this) - id;
}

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
istream & operator>>(istream & is, Participaciones & participaciones)
{
    participaciones.EliminaTodos(); // Limpiamos la coleccion

    Participacion p;

    while (is >> p) { // Lee cada participacion
        participaciones.Aniade(p);
    }

    return is;
}

/************************************************************************/
// Operador de salida
// Escribe una serie de objetos Participacion en un flujo de salida.
// Cada objeto Participacion se escribe en una nueva línea.
// Parámetros:
//      os: Flujo de salida donde se escribirán los datos.
//      participaciones: Objeto Participaciones con los datos a escribir.
// Devuelve:
//      El flujo de salida modificado.
ostream & operator<<(ostream & os, const Participaciones & participaciones)
{
    for (int i = 0; i < participaciones.usados; i++) {
        os << participaciones.las_participaciones[i] << endl;
    }

    return os;
}

/************************************************************************/
// Método de escritura
// Guarda un dato Participaciones en un fichero de texto llamado nombre.
// Si la colección está vacía no se crea el fichero.
// La colección no se modifica.
void Participaciones::EscribirParticipacion(const string & nombre) const
{
    if (!(usados == 0)) {
        ofstream archivo(nombre);

        archivo << Configuracion::CABECERA_PARTICIPACIONES << endl;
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
// Lee un dato Participaciones desde un fichero de texto llamado nombre.
// La colección siempre se modifica. Si contuviera algún dato, será
// sustituido por los datos leídos. Si el fichero no es válido, queda vacía.
void Participaciones::LeerParticipaciones(const string & nombre)
{
    EliminaTodos(); // Limpia la colección antes de leer

    ifstream fi(nombre);

    if(fi.is_open()) {
        LeeFlujoParticipaciones(fi);

        fi.close();
    }
}

/************************************************************************/
// Reserva memoria para los datos de la colección.
// Parámetros:
//      num_casillas, número de elementos a reservar.
void Participaciones::ReservarMemoria(const int num_casillas)
{
    las_participaciones = nullptr;
    usados = 0;
    capacidad = 0;

    if (num_casillas >= 0) {
        las_participaciones = new Participacion[num_casillas];   
        capacidad = num_casillas;
    }
}

/************************************************************************/
// Libera la memoria ocupada por la colección.
void Participaciones::LiberarMemoria()
{
    if (las_participaciones) {
        delete[] las_participaciones;

        las_participaciones = nullptr; 
        capacidad = 0; 
        usados = 0;
    }
}

/************************************************************************/
// Copia los datos desde otro objeto de la clase.
// Parámetros:
//      otro, la colección de la que se copiarán los datos.
// PRE: Se ha reservado memoria para los datos.
void Participaciones::CopiarDatos(const Participaciones & otro)
{
    // Copia los valores de los campos privados desde "otro" 
    capacidad = otro.capacidad;
    usados = otro.usados;

    // Copiar los objetos de los datos
    for (int i = 0; i < otro.usados; i++) {
        las_participaciones[i] = otro.las_participaciones[i]; 
    }
}

/************************************************************************/
// Redimensiona el vector dinámico.
// Además, copia todos los datos en el "nuevo" vector.
// La redimensión es por bloques (TAM_BLOQUE)
void Participaciones::Redimensiona()
{
    // Aumentar la capacidad y reservar la memoria
    int nueva_capacidad = capacidad + TAM_BLOQUE ; 
    Participacion * nuevo_datos = new Participacion[nueva_capacidad];

    // Copiar los datos existentes al nuevo array
    for (int i = 0; i < usados; i++){
        nuevo_datos[i] = las_participaciones[i];
    }

    // Liberar la memoria del array antiguo
    delete[] las_participaciones;

    // Actualizar el puntero y la capacidad
    las_participaciones = nuevo_datos;
    capacidad = nueva_capacidad;
}

/************************************************************************/
// Reajusta el vector para que Capacidad() == Usados()
// Devuelve: (no devuelve nada).
// POST: La capacidad del vector se ajusta para que sea igual al número
// de elementos usados.
void Participaciones::Reajustar()
{
    // reajusta si la capacidad es mayor al numero de casillas en uso
    if (usados < capacidad) {
        Participacion * antigua_memoria = las_participaciones;

        // Reservar memoria con la capacidad siendo los elementos usados.
        ReservarMemoria(usados);

        // Copiamos los datos
        for (int i = 0; i < usados; i++) {
            las_participaciones[i] = antigua_memoria[i];
        }

        // Liberamos la memoria al final
        delete[] antigua_memoria;
    }
}

/************************************************************************/
// Lee de un flujo los datos "Participaciones". No libera memoria.
// Parámetros:
// - is, flujo de entrada.
// El flujo debe tener un formato correcto
void Participaciones :: LeeFlujoParticipaciones (istream & is)
{
    // Reserva memoria para los datos que se van a extraer.
    ReservarMemoria(TAM_BLOQUE);

    string cad;

    getline(is, cad);

    // Se comprueba que el fichero cumpa CONDICIONES
    // y se eliminan los comentarios 
    if(cad == Configuracion::CABECERA_PARTICIPACIONES) {
        while(is.peek() == Configuracion::CAR_COMENTARIO) {
            getline(is,cad);
        }
        
        is >> (*this);
    }    
}

/************************************************************************/