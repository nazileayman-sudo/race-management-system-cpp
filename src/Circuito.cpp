/***************************************************************************/
/***************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero: circuito.cpp
//
/***************************************************************************/
/***************************************************************************/

#include "Circuito.h"
#include "utils.h"

/***************************************************************************/
/***************************************************************************/
// Constructor por defecto
//  Se crea un objeto vacío
/***************************************************************************/
Circuito::Circuito() : IdCircuito(0), Nombre("VOID"), Precio(0.0) {}

/***************************************************************************/
/***************************************************************************/
// Constructor con parámetros
// Parámetros:
// - IdCircuito: int - Identificador del circuito.
// - Nombre: string - Nombre del circuito.
// - Precio: double - Precio del circuito.
// Inicializa los datos con los valores proporcionados.
/***************************************************************************/
Circuito::Circuito(int IdCircuito, string Nombre, double Precio) 
    : IdCircuito(IdCircuito), Nombre(Nombre), Precio(Precio) {}

/***************************************************************************/
/***************************************************************************/
// Método para obtener el IdCircuito
// Devuelve: int - El identificador del circuito.
/***************************************************************************/
int Circuito::GetIdCircuito() const {
    return IdCircuito;
}

/***************************************************************************/
// Método para establecer el IdCircuito
// Parámetros:
// - IdCircuito: int - Nuevo identificador del circuito.
// Establece el nuevo identificador del circuito con el valor proporcionado.
/***************************************************************************/
void Circuito::SetIdCircuito(int NuevoIdCircuito) {
    IdCircuito = NuevoIdCircuito;
}

/***************************************************************************/
// Método para obtener el nombre del circuito
// Devuelve: string - El nombre del circuito.
/***************************************************************************/
string Circuito::GetNombre() const {
    return Nombre;
}

/***************************************************************************/
// Método para establecer el nombre del circuito
// Parámetros:
// - Nombre: string - Nuevo nombre del circuito.
// Establece el nuevo nombre del circuito con el valor proporcionado.
/***************************************************************************/
void Circuito::SetNombre(string NuevoNombre) {
    Nombre = NuevoNombre;
}

/***************************************************************************/
// Método para obtener el Precio
// Devuelve: double - El precio del circuito.
/***************************************************************************/
double Circuito::GetPrecio() const {
    return Precio;
}

/***************************************************************************/
// Método para establecer el Precio
// Parámetros:
// - Precio: double - Nuevo precio del circuito.
// Establece el nuevo precio del circuito con el valor proporcionado.
/***************************************************************************/
void Circuito::SetPrecio(double NuevoPrecio) {
    Precio = NuevoPrecio;
}

/***************************************************************************/
// Método ToString
// Devuelve:
//      Un string que representa todos los campos del objeto circuito.
// Este método concatena los atributos del objeto en un formato legible
// y devuelve la representación como un string.
/***************************************************************************/
string Circuito::ToString(bool Detalle) const {
    string resultado;

    if (Detalle){
        resultado =
        "[C" +
        FormatInt(IdCircuito, 2, '0') + " | " + 
        FormatString(Nombre, 50) + " | " + 
        FormatDouble(Precio, 5, 2) +  " €" +
        " ]";
    }else{
        resultado =
        "[" +
        FormatString(Nombre, 50) + " | " + 
        FormatDouble(Precio, 5, 2) +  " €" +
        "]" + "\n";
    }

    return resultado;
}

// OPERADORES LÓGICOS 

// Compara si dos objetos Circuito son iguales por su IdSocio.
// Parámetros:
//      otro: Otro objeto Circuito para comparar.
// Devuelve:
//      true si los IdCarrera son idénticos, false en caso contrario.
bool Circuito :: operator==(const Circuito& otro) const
{
    return (IdCircuito == otro.IdCircuito);
}

// Compara si dos objetos Circuito son diferentes por su IdSocio.
// Parámetros:
//      otro: Otro objeto Circuito para comparar.
// Devuelve:
//      true si los IdCarrera son diferentes, false en caso contrario.
bool Circuito :: operator!=(const Circuito& otro) const
{
    return !(*this == otro);
}

/***************************************************************************/
/***************************************************************************/