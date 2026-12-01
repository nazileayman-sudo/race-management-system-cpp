/************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero: Carreras.cpp
//
/************************************************************************/

#include "Carreras.h"
#include <fstream>
#include <sstream>
#include <Configuracion.h>

/************************************************************************/
// Operador de asignación.
// Parámetros:
//      otro, el objeto Carreras que se va a copiar.
// Devuelve: una referencia al objeto actual.
// POST: Se copian los datos del objeto "otro" al objeto actual,
//       liberando primero la memoria ocupada por el objeto actual.
Carreras& Carreras::operator=(const Carreras& otro)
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
Carreras::Carreras () : las_carreras(nullptr), usados(0), capacidad(0) {} 

/************************************************************************/
// Constructor con/sin argumentos.
// Parámetros:
//      capacidad_inicial, capacidad inicial de la colección.
// Devuelve: un objeto de la clase Carreras.
// PRE: 1 <= capacidad o nada
Carreras :: Carreras(int ncapacidad)
{
    las_carreras = new Carrera[capacidad];
    usados = 0;
    capacidad = ncapacidad;
}

/************************************************************************/
// Constructor de copia.
// Parámetros:
//      otro, la colección de la que se copiarán los valores.
// Devuelve: un objeto de la clase Carreras.
Carreras :: Carreras(const Carreras & otro)
{
    ReservarMemoria(otro.capacidad);
    CopiarDatos(otro);
}

/************************************************************************/
// Constructor para un objeto Carreras a partir de la
// información guardada en un fichero de texto "nombre"
Carreras::Carreras(const string & nombre)
{
    ifstream fi(nombre);

    if(fi.is_open()) {
        LeeFlujoCarreras(fi);

        fi.close();
    }
}

/************************************************************************/
// Destructor.
// Libera la memoria ocupada por la colección.
Carreras :: ~Carreras()
{
    LiberarMemoria();
}

/************************************************************************/
// Devuelve el número de elementos usados en la colección.
// Parámetros: (no hay parámetros).
// Devuelve: el número de elementos usados.
int Carreras :: Usados() const
{
    return usados;
}

/************************************************************************/
// Devuelve la capacidad total de la colección.
// Parámetros: (no hay parámetros).
// Devuelve: la capacidad total de la colección.
int Carreras :: Capacidad() const
{
    return capacidad;
}

/************************************************************************/
// Consulta si la colección está vacía.
// Parámetros: (no hay parámetros).
// Devuelve: true si la colección está vacía, false en caso contrario.
bool Carreras :: EstaVacio() const
{
    return (las_carreras == nullptr);
}

/************************************************************************/
// Elimina todos los valores de la colección.
// Parámetros: (no hay parámetros).
// Devuelve: (no devuelve nada).
// POST: EstaVacio() == true
// POST: Capacidad() == TAM_BLOQUE
void Carreras :: EliminaTodos()
{
    LiberarMemoria();
    ReservarMemoria(TAM_BLOQUE);
}

/***********************************************************************/
// Ordena las carreras en la secuencia (por inserción)
// , basado en el identificador dE la carrera (IdCarrera).
/***********************************************************************/
void Carreras::Ordena()
{
    for (int i = 1; i < usados; i++) {
        Carrera min = las_carreras[i]; 
        int j = i - 1;

        while (j >= 0 && las_carreras[j].GetIdCarrera() > min.GetIdCarrera()) {
            las_carreras[j + 1] = las_carreras[j]; 
            j--; 
        }

        las_carreras[j + 1] = min;
    }
}

/************************************************************************/
// Añade un valor al vector dinámico.
// El nuevo elemento se coloca al final del vector.
// Parámetros:
//      valor, el valor que se añade a la colección.
// NOTA: Si no hay espacio libre, se pide espacio adicional.
void Carreras :: Aniade(const Carrera & valor)
{
    if (usados >= capacidad) {
        Redimensiona();
    }

    las_carreras[usados] = valor;
    usados++;
}

/************************************************************************/
// Inserta un valor en una posición específica.
// Parámetros:
//      valor, el valor que se añade a la colección.
//      pos, la posición donde se insertará el valor.
// PRE: 1 <= pos <= Usados() + 1
void Carreras :: Inserta(const Carrera & valor, int pos)
{
    if (usados >= capacidad) {
        Redimensiona();
    }

     // Algoritmo de insercion
    for (int i = usados; i >= pos; i--) {
        las_carreras[i] = las_carreras[i - 1];
    }
    las_carreras[pos - 1] = valor;

    usados++;
}

/************************************************************************/
// Elimina un valor en una posición específica.
// Parámetros:
//      pos, la posición del valor a eliminar.
// PRE: 1 <= pos <= Usados()
void Carreras :: Elimina(int pos)
{
    for (int i = pos - 1; i < usados - 1; i++) {
        las_carreras[i] = las_carreras[i + 1];
    }
    usados--;
}

/************************************************************************/
// Devuelve una referencia al elemento de la posición "pos".
// Parámetros:
//      pos, posición del elemento a devolver.
// PRE: 1 <= pos <= Usados()
// Devuelve: una referencia al elemento en la posición especificada.
Carrera & Carreras :: Elemento(const int pos)
{
    return las_carreras[pos - 1]; 
}

/************************************************************************/
// Sobrecargada const
const Carrera & Carreras :: Elemento(const int pos) const
{
    return las_carreras[pos - 1];
}

/************************************************************************/
// Devuelve la posición de un dato Carrera, dado su IdCarrera.
// Parámetros:
//      el_IdCarrera, el identificador de la carrera a buscar.
// Devuelve: la posición de la carrera, o -1 si no está registrada.
int Carreras :: PosCarreraPorId(int el_IdCarrera) const
{
    bool encontrado = false;
    int pos_encontrado = -1;

    for (int i = 0; i < usados && !encontrado; i++) {
        if (las_carreras[i].GetIdCarrera() == el_IdCarrera) {
            encontrado = true;
            pos_encontrado = i + 1;
        }
    }
    
    return pos_encontrado;
}

/************************************************************************/
// Devuelve un dato Carrera, dado su IdCarrera.
// Parámetros:
//      el_IdCarrera, el identificador de la carrera a buscar.
// Devuelve: un objeto Carrera, o un objeto vacío si no está registrado.
Carrera Carreras :: GetCarreraPorId(int el_IdCarrera) const
{
    Carrera id_encontrado;
    int pos;

    pos = PosCarreraPorId(el_IdCarrera);

    if (pos != -1)
    {
        id_encontrado = las_carreras[pos - 1];
    }

    // Devolvemos id_encontrado, que será un objeto vacío si no se encontró
    return id_encontrado; 
}

/***********************************************************************/
// Devuelve una secuencia de carreras que pertenecen al circuito
// identificado por el_IdCircuito. Si no hay carreras para ese circuito,
// devuelve una secuencia vacía.
Carreras Carreras::GetCarrerasPorCircuito(int el_IdCircuito)
{
    Carreras resultado; 

    for (int i = 0; i < usados; i++) { 
        if (las_carreras[i].GetIdCircuito() == el_IdCircuito) { 
            resultado.Aniade(las_carreras[i]);
        }
    }

    return resultado;
}

/***********************************************************************/
// Devuelve true si existe una Carrera con un Id que recibe como parámetro
//la funcion. Si no hay carrera con dicho Id,
// devuelve false
bool Carreras :: ExisteCarreraPorId(int el_IdCarrera) const
{
    bool existe = false;
    int pos;

    pos = PosCarreraPorId(el_IdCarrera);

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
Carrera & Carreras :: operator[](int pos)
{
    return Elemento(pos);
}

// Versión constante del operador [].
const Carrera & Carreras :: operator[](int pos) const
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
Carrera & Carreras :: operator()(int pos)
{
    return Elemento(pos);
}

// Versión constante del operador ().
const Carrera & Carreras :: operator()(int pos) const
{
    return Elemento(pos);
}

// OPERADORES LÓGICOS

// Compara si dos objetos Carreras son iguales.
// Dos objetos Carreras son iguales si contienen el mismo número de objetos y
// con los mismos IdCarrera (sin importar el orden).
// Parámetros:
//      otro: Otro objeto Carreras para comparar.
// Devuelve:
//      true si son iguales, false en caso contrario.
bool Carreras :: operator==(const Carreras& otro) const
{
    bool iguales;
    iguales = usados == otro.usados;

    if (iguales) {
        for (int i = 1; i <= usados && iguales; i++)
            if (las_carreras[i] == otro.las_carreras[i])
                iguales = true;
    }
    return iguales;
}

// Compara si dos objetos Carreras son diferentes.
// Parámetros:
//      otro: Otro objeto Carreras para comparar.
// Devuelve:
//      true si son diferentes, false en caso contrario.
bool Carreras :: operator!=(const Carreras& otro) const
{
    return !((*this) == otro);
}

// Compara si el primer objeto Carreras tiene más elementos que el segundo.
// Parámetros:
//      otro: Otro objeto Carreras para comparar.
// Devuelve:
//      true si el primero tiene más elementos, false en caso contrario.
bool Carreras :: operator>(const Carreras& otro) const
{
    return usados > otro.usados;
}

// Compara si el primer objeto Carreras tiene más o igual elementos que
// el segundo.
// Parámetros:
//      otro: Otro objeto Carreras para comparar.
// Devuelve:
//      true si el primero tiene más o igual elementos, false en caso
// contrario.
bool Carreras :: operator>=(const Carreras& otro) const
{
     return (((*this) > otro) || ((*this) == otro));
}

// Compara si el primer objeto Carreras tiene menos elementos que el segundo.
// Parámetros:
//      otro: Otro objeto Carreras para comparar.
// Devuelve:
//      true si el primero tiene menos elementos, false en caso contrario.
bool Carreras :: operator<(const Carreras& otro) const
{
    return (!(((*this) > otro) || ((*this) == otro)));
}

// Compara si el primer objeto Carreras tiene menos o igual elementos
// que el segundo.
// Parámetros:
//      otro: Otro objeto Carreras para comparar.
// Devuelve:
//      true si el primero tiene menos o igual elementos, false en
// caso contrario.
bool Carreras :: operator<=(const Carreras& otro) const
{
    return (((*this) < otro) || ((*this) == otro));
}

// Implementa la intersección matemática.
// Devuelve un nuevo objeto Carreras que contiene todos los datos
// Carrera comunes
// entre los dos operandos Carreras. No modifica ningún operando.
// Para la comparación considera únicamente el campo IdCarrera.
// Parámetros:
//      otro: Otro objeto Carreras para realizar la intersección.
// Devuelve:
//      Un nuevo objeto Carreras con los elementos comunes.
Carreras Carreras :: operator*(const Carreras& otro) const
{
    Carreras interseccin;

    for( int i = 0; i < usados; i++)
        if (otro.ExisteCarreraPorId(las_carreras[i].GetIdCarrera()))

            interseccin.Aniade(las_carreras[i]);

    return interseccin;
}

// OPERADORES DE INCLUSIÓN/PERTENENCIA

// Versión 1: [Carreras] && [Carreras]
// Comprueba si el primer objeto Carreras contiene todos los datos que están 
// en el segundo objeto Carreras.
// Parámetros:
//      otro: Otro objeto Carreras para verificar inclusión.
// Devuelve:
//      true si el segundo es subconjunto del primero, false en caso
//      contrario.
bool operator&&(const Carreras & carreras, const Carreras & otro)
{
    return ((carreras * otro) == otro);

}

// Versión 2: [Carreras] && [Carrera] 
// Comprueba si el objeto Carreras contiene al dato Carrera.
// Solo se compara el campo IdCarrera.
// Parámetros:
//      carrera: Objeto Carrera para verificar pertenencia.
// Devuelve:
//      true si el carrera está contenido en Carreras, false en caso contrario.
bool operator&&(const Carreras & carreras, const Carrera & carrera)
{
    Carreras carreras_nuevo;
    carreras_nuevo.Aniade(carrera);

    //  return ((carreras * carreras_nuevo) == carreras_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((carreras * carreras_nuevo).usados != 0);
}

// Versión 3: [Carrera] && [Carreras]
// Comprueba si el dato Carrera está contenido en el objeto Carreras.
// Solo se compara el campo IdCarrera.
// Parámetros:
//      carrera: Objeto Carrera para verificar pertenencia.
//      carreras: Objeto Carreras donde buscar.
// Devuelve:
//      true si el carrera está contenido en Carreras, false en caso contrario.
bool operator && (const Carrera & carrera, const Carreras & carreras)
{
    Carreras carreras_nuevo;
    carreras_nuevo.Aniade(carrera);

    //  return ((carreras * carreras_nuevo) == carreras_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((carreras * carreras_nuevo).usados != 0);
}


// Versión 4: [Carreras] && [int]
// Comprueba si el objeto Carreras contiene un dato Carrera cuyo campo IdCarrera
// coincide con el int dado.
// Parámetros:
//      id: Valor entero del IdCarrera a buscar.
// Devuelve:
//      true si existe un carrera con ese IdCarrera, false en caso contrario.
bool operator && (const Carreras & carreras, const int id)
{
    Carrera carrera_nueva;
    carrera_nueva.SetIdCarrera(id);

    Carreras carreras_nueva;
    carreras_nueva.Aniade(carrera_nueva);

    //  return ((carreras * carreras_nuevo) == carreras_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((carreras * carreras_nueva).usados != 0);

}

// Versión 5: [int] && [Carreras]
// Comprueba si el valor int dado coincide con el valor de algún
//campo IdCarrera
// de un dato Carrera del objeto Carreras.
// Parámetros:
//      id: Valor entero del IdCarrera a buscar.
//      carreras: Objeto Carreras donde buscar.
// Devuelve:
//      true si existe un carrera con ese IdCarrera, false en caso contrario.
bool operator&&(const int id, const Carreras & carreras)
{
    Carrera carrera_nueva;
    carrera_nueva.SetIdCarrera(id);

    Carreras carreras_nueva;
    carreras_nueva.Aniade(carrera_nueva);

    //  return ((carreras * carreras_nuevo) == carreras_nuevo);

    // debido al nivel superior de abstracción de los operadores
    // podemos en cambio comprobar si la interseccion NO es NULA
    // evitando así el operador ==

    return ((carreras * carreras_nueva).usados != 0);

}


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
Carreras operator + (const Carreras & uno, const Carreras& otro)
{
    Carreras carreras_nuevo = uno; // copia de la primera secuencia
    
    for (int pos = 0; pos<otro.usados; pos++) {
        if (!(uno.ExisteCarreraPorId(otro[pos + 1].GetIdCarrera())))
        carreras_nuevo.Aniade(otro.las_carreras[pos]);
    }

    return carreras_nuevo;
}

// Versión 2: [Carreras] + [Carrera]
// Añade un dato Carrera al final de una copia del objeto Carreras.
// No se añadirá si su IdCarrera ya existe en la colección.
// Parámetros:
//      carrera: Objeto Carrera a añadir.
// Devuelve:
//      Un nuevo objeto Carreras con el carrera añadido si procede.
Carreras operator + (const Carreras & carreras, const Carrera & carrera)
{
    Carreras nueva;
    nueva.Aniade(carrera);

    return (carreras + nueva); // Llama a la VERSION 1
}

// Versión 3: [Carrera] + [Carreras]
// Inserta el dato Carrera al principio de una copia del objeto Carreras.
// No se añadirá si su IdCarrera ya existe en la colección.
// Parámetros:
//      carrera: Objeto Carrera a insertar.
//      carreras: Objeto Carreras donde insertar.
// Devuelve:
//      Un nuevo objeto Carreras con el carrera insertado si procede.
Carreras operator + (const Carrera & carrera, const Carreras & carreras)
{
    Carreras nueva;
    nueva.Aniade(carrera);

    return (nueva + carrera); // Llama a la VERSION 1
}

// OPERADORES COMBINADOS DE ADICIÓN

// Versión 1: [Carreras] += [Carreras]
// Todos los valores del objeto explícito se añaden (en el mismo orden)
// al objeto implícito. No se añadirá un Carrera cuando el valor de su campo
// IdCarrera ya se encuentra en el objeto implícito.
// Parámetros:
//      otro: Objeto Carreras cuyos elementos se añadirán.
// Devuelve:
//      Referencia al objeto implícito modificado.
Carreras & Carreras :: operator += (const Carreras& otro)
{
    return (*this) = (*this) + otro;
}

// Versión 2: [Carreras] += [Carrera]
// Añade un dato Carrera al final del objeto implícito.
// No se añadirá si su IdCarrera ya existe en la colección.
// Parámetros:
//      carrera: Objeto Carrera a añadir.
// Devuelve:
//      Referencia al objeto implícito modificado.
Carreras & Carreras :: operator+=(const Carrera& carrera)
{
    return (*this) = (*this) + carrera;
}

// OPERADORES ARITMÉTICOS DE ELIMINACIÓN

// Versión 1: [Carreras]- [Carreras]
// Elimina de una copia del objeto implícito los datos Carrera cuyo
// campo clave
// (IdCarrera) esté presente en los datos Carrera del objeto explícito.
// Parámetros:
//      otro: Objeto Carreras cuyos IdCarrera servirán para eliminar.
// Devuelve:
//      Un nuevo objeto Carreras con los elementos eliminados si procede.
Carreras Carreras :: operator - (const Carreras & otro) const
{
    Carreras tmp(*this); // COpia del objeto implicito

    for (int pos = 1; pos <= otro.usados; pos++) {
        if(ExisteCarreraPorId(otro[pos].GetIdCarrera()))
            tmp.Elimina(tmp.PosCarreraPorId(otro[pos].GetIdCarrera()));
    }
    return (tmp);
}

// Versión 2: [Carreras]- [Carrera]
// Elimina de una copia del objeto Carreras el dato Carrera cuyo campo clave
// (IdCarrera) sea igual al del valor incluido en el objeto Carrera.
// Parámetros:
//      carrera: Objeto Carrera cuyo IdCarrera servirá para eliminar.
// Devuelve:
//      Un nuevo objeto Carreras con el elemento eliminado si procede.
Carreras Carreras :: operator - (const Carrera & carrera) const
{
    Carreras resultado;
    resultado.Aniade(carrera);

    return (*this) - resultado; // Llama a la VERSION 1
}

// Versión 3: [Carreras]- [int]
// Elimina de una copia del objeto Carreras el dato Carrera cuyo campo clave
// (IdCarrera) sea igual al int dado.
// Parámetros:
//      id: Valor entero del IdCarrera a eliminar.
// Devuelve:
//      Un nuevo objeto Carreras con el elemento eliminado si procede.
Carreras Carreras :: operator - (int id) const
{
    Carrera carrera_nueva;
    carrera_nueva.SetIdCarrera(id);

    Carreras resultado;
    resultado.Aniade(carrera_nueva);

    return (*this) - resultado; // Llama a la VERSION 1
}

// OPERADORES COMBINADOS DE ELIMINACIÓN

// Versión 1: [Carreras]-= [Carreras]
// Elimina del objeto implícito los datos Carrera cuyo campo clave (IdCarrera)
// coincida con algún dato Carrera del objeto explícito.
// Parámetros:
//      otro: Objeto Carreras cuyos IdCarrera servirán para eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Carreras & Carreras :: operator -= (const Carreras& otro)
{
    return (*this) = (*this) - otro;
}

// Versión 2: [Carreras]-= [Carrera]
// Elimina del objeto implícito el dato Carrera cuyo campo clave (IdCarrera)
// sea igual al valor dado.
// Parámetros:
//      carrera: Objeto Carrera cuyo IdCarrera servirá para eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Carreras & Carreras :: operator -= (const Carrera& carrera)
{
    return (*this) = (*this) - carrera;
}

// Versión 3: [Carreras]-= [int]
// Elimina del objeto implícito el dato Carrera cuyo campo clave (IdCarrera)
// sea igual al int dado.
// Parámetros:
//      id: Valor entero del IdCarrera a eliminar.
// Devuelve:
//      Referencia al objeto implícito modificado.
Carreras & Carreras :: operator -= (int id)
{
    return (*this) = (*this) - id;
}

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
istream & operator>>(istream & is, Carreras & carreras)
{
    carreras.EliminaTodos(); // Limpiamos la coleccion antes de nada

    Carrera carrera;
    
    while (is >> carrera) { // Lee cada carrera del flujo
        carreras.Aniade(carrera); // Añade la carrera a la colección
    }
    
    return is;
}

/************************************************************************/
// Operador de salida
// Escribe una serie de objetos Carrera en un flujo de salida.
// Cada objeto Carrera se escribe en una nueva línea.
// Parámetros:
//      os: Flujo de salida donde se escribirán los datos.
//      carreras: Objeto Carreras que contiene los datos a escribir.
// Devuelve:
//      El flujo de salida modificado.
ostream & operator<<(ostream & os, const Carreras & carreras)
{
    for (int i = 0; i < carreras.usados; i++) {
        os << carreras.las_carreras[i] << endl;
    }
    
    return os; 
}

/************************************************************************/
// Método de escritura
// Guarda un dato Carreras en un fichero de texto llamado nombre.
// Si la colección está vacía no se crea el fichero.
// La colección no se modifica.
void Carreras::EscribirCarrera(const string & nombre) const
{
    if (!(usados == 0)) {
        ofstream archivo(nombre);

        archivo << Configuracion::CABECERA_CARRERAS << endl;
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
// Lee un dato Carreras desde un fichero de texto llamado nombre.
// La colección siempre se modifica.
// Si contuviera algún dato, su contenido será sustituido por los datos leídos.
void Carreras::LeerCarreras(const string & nombre)
{
    EliminaTodos(); // Limpia la colección antes de leer

    ifstream fi(nombre);

    if(fi.is_open()) {
        LeeFlujoCarreras(fi);

        fi.close();
    }
}

/************************************************************************/
// Reserva memoria para los datos de la colección.
// Parámetros:
//      num_casillas, número de elementos a reservar.
void Carreras :: ReservarMemoria(const int num_casillas)
{
    las_carreras = nullptr;
    usados  = 0;
    capacidad  = 0;

    if (num_casillas >= 0) {
        las_carreras = new Carrera [num_casillas];   
        capacidad = num_casillas;
    }
}

/************************************************************************/
// Libera la memoria ocupada por la colección.
void Carreras::LiberarMemoria()
{
    if (las_carreras) {
    delete [] las_carreras;

    las_carreras = nullptr; 
    capacidad = 0; 
    usados = 0;
    }
}

/************************************************************************/
// Copia los datos desde otro objeto de la clase.
// Parámetros:
//      otro, la colección de la que se copiarán los datos.
// PRE: Se ha reservado memoria para los datos.
void Carreras::CopiarDatos(const Carreras & otro)
{
    // Copia los valores de los campos privados desde "otro" 
    capacidad = otro.capacidad;
    usados = otro.usados;

    // Copiar los objetos de los datos
    for (int i = 0; i < otro.usados; i++) {
        las_carreras[i] = otro.las_carreras[i]; 
    }
}

/************************************************************************/
// Redimensiona el vector dinámico.
// Además, copia todos los datos en el "nuevo" vector.
// La redimensión es por bloques (TAM_BLOQUE)
void Carreras::Redimensiona()
{
    // Duplicar la capacidad y reservar la memoria
    int nueva_capacidad = capacidad + TAM_BLOQUE ; 
    Carrera * nuevo_datos = new Carrera[nueva_capacidad];

    // Copiar los datos existentes al nuevo array
    for (int i = 0; i < usados; i++){
        nuevo_datos[i] = las_carreras[i];
    }

    // Liberar la memoria del array antiguo
    delete [] las_carreras;

    // Actualizar el puntero y la capacidad
    las_carreras = nuevo_datos;
    capacidad = nueva_capacidad;
}

/************************************************************************/
// Serializa la colección.
// Parámetros:
//      titulo, título opcional para la serialización.
// Devuelve: un string que representa la colección.
string Carreras::ToString(bool detalle) const
{
    string cad;
    if (usados > 0) 
        cad += las_carreras[0].ToString(detalle);

    for (int i = 1; i < usados; i++) {
        cad += las_carreras[i].ToString(detalle);
    }

    return cad;
}

/************************************************************************/
// Reajusta el vector para que Capacidad() == Usados()
// Devuelve: (no devuelve nada).
// POST: La capacidad del vector se ajusta para que sea igual al número
// de elementos usados.
void Carreras::Reajustar()
{
    // reajusta si la capacidad es mayor al numero de casillas en uso
    if (usados < capacidad) {
        Carrera * antigua_memoria = las_carreras;

        // Reservar memoria con la capacidad siendo los elementos usados.
        ReservarMemoria(usados);

        // Copiamos los datos
        for (int i = 0; i < usados; i++) {
            las_carreras[i] = antigua_memoria[i];
        }

        // Liberamos la memoria al final
        delete[] antigua_memoria;
    }
}

/************************************************************************/
// Lee de un flujo los datos "Carreras". No libera memoria.
// Parámetros:
// - is, flujo de entrada.
// El flujo debe tener un formato correcto
void Carreras :: LeeFlujoCarreras (istream & is)
{
    // Reserva memoria para los datos que se van a extraer.
    ReservarMemoria(TAM_BLOQUE);

    string cad;

    getline(is, cad);

    // Se comprueba que el fichero cumpa CONDICIONES
    // y se eliminan los comentarios 
    if(cad == Configuracion::CABECERA_CARRERAS) {
        while(is.peek() == Configuracion::CAR_COMENTARIO) {
            getline(is,cad);
        }
        
        is >> (*this);
    }    
}

/************************************************************************/