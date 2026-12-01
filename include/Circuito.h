/************************************************************************/
/************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero: circuito.h
//
/************************************************************************/
/************************************************************************/

#ifndef CIRCUITO_H
#define CIRCUITO_H

#include <string>
using namespace std;

/************************************************************************/
/************************************************************************/
// Clase Circuito
// Gestiona la información de interés de cada circuito.
//
// Datos:
// - IdCircuito: int - Identificador único del circuito.
// - Nombre: string - Nombre del circuito.
// - Precio: double - Precio del circuito.
/************************************************************************/

class Circuito {
private:
    int IdCircuito;      // Identificador del circuito
    string Nombre;       // Nombre del circuito
    double Precio;       // Precio del circuito

public:
    /************************************************************************/
    /************************************************************************/
    // Constructor por defecto
    //  Se crea un objeto vacío
    /************************************************************************/
    Circuito();

    /************************************************************************/
    // Constructor con parámetros
    // Parámetros:
    // - IdCircuito: int - Identificador del circuito.
    // - Nombre: string - Nombre del circuito.
    // - Precio: double - Precio del circuito.
    /************************************************************************/
    Circuito(int IdCircuito, string Nombre, double Precio);

    /************************************************************************/
    // Método para obtener el IdCircuito
    // Devuelve: int - El identificador del circuito.
    /************************************************************************/
    int GetIdCircuito() const;

    /************************************************************************/
    // Método para establecer el IdCircuito
    // Parámetros:
    // - IdCircuito: int - Nuevo identificador del circuito.
    /************************************************************************/
    void SetIdCircuito(int IdCircuito);

    /************************************************************************/
    // Método para obtener el nombre del circuito
    // Devuelve: string - El nombre del circuito.
    /************************************************************************/
    string GetNombre() const;

    /************************************************************************/
    // Método para establecer el nombre del circuito
    // Parámetros:
    // - Nombre: string - Nuevo nombre del circuito.
    /************************************************************************/
    void SetNombre(string Nombre);

    /************************************************************************/
    /************************************************************************/
    // Método para obtener el Precio
    // Devuelve: double - El precio del circuito.
    /************************************************************************/
    double GetPrecio() const;

    /************************************************************************/
    // Método para establecer el Precio
    // Parámetros:
    // - Precio: double - Nuevo precio del circuito.
    /************************************************************************/
    void SetPrecio(double Precio);

    /************************************************************************/
    // Método ToString
    //Parametros: bool - Detalle; Representa si se desea incluir C0* o no
    // Devuelve:
    //      Un string que representa todos los campos de objeto circuito.
    /************************************************************************/
    string ToString(bool Detalle = true) const;

    // OPERADORES LÓGICOS 

    // Compara si dos objetos Circuito son iguales por su IdSocio.
    // Parámetros:
    //      otro: Otro objeto Circuito para comparar.
    // Devuelve:
    //      true si los IdCircuito son idénticos, false en caso contrario.
    bool operator==(const Circuito& otro) const;

    // Compara si dos objetos Circuito son diferentes por su IdSocio.
    // Parámetros:
    //      otro: Otro objeto Circuito para comparar.
    // Devuelve:
    //      true si los IdCircuito son diferentes, false en caso contrario.
    bool operator!=(const Circuito& otro) const;
};

/************************************************************************/
/************************************************************************/

#endif