/***************************************************************************/
/***************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero: Participacion.cpp
//
/***************************************************************************/
/***************************************************************************/

#include "Participacion.h"
#include "utils.h"

/***************************************************************************/
/***************************************************************************/
// Constructor por defecto
// - IdSocio se inicializa a 0.
// - IdCarrera se inicializa a 0.
/***************************************************************************/
Participacion::Participacion() : IdSocio(0), IdCarrera(0) {}

/***************************************************************************/
/***************************************************************************/
// Constructor con parámetros
// Parámetros:
// - IdSocio: int - Identificador del socio.
// - IdCarrera: int - Identificador de la carrera/evento.
// Inicializa los datos con los valores proporcionados.
/***************************************************************************/
Participacion::Participacion(int IdSocio, int IdCarrera) 
    : IdSocio(IdSocio), IdCarrera(IdCarrera) {}

/***************************************************************************/
/***************************************************************************/
// Constructor que recibe una línea de texto
// Inicializa un objeto Participacion a partir de una línea de texto.
// Parámetros:
// - linea: Línea de texto que contiene los datos de la participación.
// - delimitador: Carácter que separa los campos en la línea
//                (por defecto es '*').
// 
// Algoritmo:
// 1. Buscar la posición del primer delimitador en la línea.
// 2. Extraer el IdSocio desde el inicio de la línea hasta el delimitador
//    y convertirlo a int.
// 3. Eliminar el campo extraído de la línea.
// 4. Buscar la posición del siguiente delimitador.
// 5. Extraer el IdCarrera desde el inicio de la línea
//    hasta el delimitador y convertirlo a int.
// 6. Al finalizar, ambos datos estarán
//    inicializados con los valores extraídos de la línea.
/***************************************************************************/
Participacion::Participacion(string linea, char delimitador) {
    size_t pos = 0;

    // EXTRAER IdSocio
    pos = linea.find(delimitador);
    IdSocio = stoi(EliminaEspaciosExtremos(linea.substr(0, pos)));
    linea.erase(0, pos + 1);

    // EXTRAER IdCarrera
    pos = linea.find(delimitador);
    IdCarrera = stoi(EliminaEspaciosExtremos(linea.substr(0, pos)));
    linea.erase(0, pos + 1);
}

/***************************************************************************/
/***************************************************************************/
// Método ToString
// Devuelve: string - Representación textual de la participación.
/***************************************************************************/
string Participacion::ToString() const {
    return "[ " + FormatString(to_string(IdSocio), 2, TipoAlineacion::Derecha)
            + ", " + FormatString(to_string(IdCarrera), 2,
            TipoAlineacion::Derecha) + "]"
            + "\n";
}

/***************************************************************************/
/***************************************************************************/
// Método para obtener el IdSocio
// Devuelve: int - El identificador del socio.
/***************************************************************************/
int Participacion::GetIdSocio() const {
    return IdSocio;
}

/***************************************************************************/
/***************************************************************************/
// Método para establecer el IdSocio
// Parámetros:
// - IdSocio: int - Nuevo identificador del socio.
/***************************************************************************/
void Participacion::SetIdSocio(int IdSocio) {
    IdSocio = IdSocio; 
}

/***************************************************************************/
/***************************************************************************/
// Método para obtener el IdCarrera
// Devuelve: int - El identificador de la carrera/evento.
/***************************************************************************/
int Participacion::GetIdCarrera() const {
    return IdCarrera;
}

/***************************************************************************/
/***************************************************************************/
// Método para establecer el IdCarrera
// Parámetros:
// - IdCarrera: int - Nuevo identificador de la carrera/evento.
/***************************************************************************/
void Participacion::SetIdCarrera(int IdCarrera) {
    IdCarrera = IdCarrera;
}

/***************************************************************************/
// OPERADORES LÓGICOS
/***************************************************************************/

// Compara si dos objetos Participacion son iguales por su IdSocio.
// Parámetros:
//      otro: Otro objeto Participacion para comparar.
// Devuelve:
//      true si los IdSocio son idénticos, false en caso contrario.
bool Participacion::operator==(const Participacion& otro) const
{
    return (IdSocio == otro.IdSocio && IdCarrera == otro.IdCarrera);
}

// Compara si dos objetos Participacion son diferentes por su IdSocio.
// Parámetros:
//      otro: Otro objeto Participacion para comparar.
// Devuelve:
//      true si los IdSocio son diferentes, false en caso contrario.
bool Participacion::operator!=(const Participacion& otro) const
{
    return !(*this == otro);
}

/***************************************************************************/
/***************************************************************************/
// CLASE PARTICIPACION - OPERADORES DE FLUJO
/***************************************************************************/
/***************************************************************************/

/***************************************************************************/
/***************************************************************************/
// Operador de extracción (>>)
// Lee los datos de una participación desde un flujo de entrada.
// Parámetros:
// - flujo: Referencia al flujo de entrada (istream).
// - participacion: Referencia al objeto Participacion donde se
//                  almacenarán los datos.
//
// Funcionamiento:
// 1. Lee una línea completa del flujo usando getline.
// 2. Extrae cada campo separado por el delimitador '*':
//    - IdSocio (convertido a int)
//    - IdCarrera (convertido a int)
// 3. Elimina espacios extremos de cada campo extraído.
// 4. Devuelve la referencia al flujo para permitir encadenamiento.
//
// PRE: El flujo debe estar abierto y contener datos válidos.
// POST: El objeto participacion contiene los datos leídos del flujo.
/***************************************************************************/
istream& operator>>(istream& flujo, Participacion & participacion)
{
    string linea;
    
    if (getline(flujo, linea)) {
        size_t pos = 0;
        char delimitador = '*';
        
    // EXTRAER IdSocio
    pos = linea.find(delimitador);
    participacion.IdSocio = stoi(EliminaEspaciosExtremos(linea.substr(0, pos)));
    linea.erase(0, pos + 1);

    // EXTRAER IdCarrera
    pos = linea.find(delimitador);
    participacion.IdCarrera = stoi(EliminaEspaciosExtremos(linea.substr
                                                            (0, pos)));
    linea.erase(0, pos + 1);
    }

    return flujo;
}

/***************************************************************************/
/***************************************************************************/
// Operador de inserción (<<)
// Escribe los datos de una participación en un flujo de salida.
// Parámetros:
// - flujo: Referencia al flujo de salida (ostream).
// - participacion: Referencia constante al objeto Participacion a escribir.
//
// Funcionamiento:
// 1. Escribe cada campo del objeto separado por el delimitador '*'.
// 2. Mantiene el mismo formato que se espera para la lectura.
// 3. Termina con el delimitador final.
//
// PRE: El flujo debe estar abierto para escritura.
// POST: Los datos de la participación se escriben en el flujo.
/***************************************************************************/
ostream& operator<<(ostream& flujo, const Participacion& participacion)
{
    flujo << participacion.IdSocio << "*"
          << participacion.IdCarrera << "*";

    return flujo;
}


/***************************************************************************/
/***************************************************************************/