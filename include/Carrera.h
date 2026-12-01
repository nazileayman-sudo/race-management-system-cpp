/************************************************************************/
/************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero: carrera.h
//
/************************************************************************/
/************************************************************************/

#ifndef CARRERA_H
#define CARRERA_H

#include <string>
#include "Fecha.h"
#include "Circuito.h"
#include <fstream>

using namespace std;

/************************************************************************/
/************************************************************************/
// Clase Carrera
// Gestiona la información de interés de cada carrera.
//
// Datos:
// - IdCarrera: int - Identificador único de la carrera/evento.
// - Distancia: double - Distancia de la carrera en kilómetros.
// - FechaCarrera: Fecha - Fecha de celebración de la carrera.
// - Poblacion: string - Lugar donde se celebra el evento.
// - Provincia: string - Provincia donde se celebra el evento.
// - Nombre: string - Nombre del evento.
// - IdCircuito: int - Código de circuito/pertenencia a un circuito.
// - Precio: double - Precio del circuito
/************************************************************************/

class Carrera {
private:
    int IdCarrera;       
    double Distancia;    
    Fecha FechaCarrera;    
    string Poblacion;       
    string Provincia;
    string Nombre;  
    double Precio;      
    int IdCircuito; 

public:
    /************************************************************************/
    /************************************************************************/
    // Constructor por defecto
    // Se crea un objeto vacio
    /************************************************************************/
    Carrera();

    /************************************************************************/
    // Constructor con parámetros
    // Parámetros:
    // - IdCarrera: int - Identificador de la carrera.
    // - Distancia: double - Distancia de la carrera.
    // - FechaCarrera: Fecha - Fecha de celebración de la carrera.
    // - Poblacion: string - Lugar donde se celebra el evento.
    // - Provincia: string - Provincia donde se celebra el evento.
    // - Nombre: string - Nombre del evento.
    // - IdCircuito: int - Código de circuito.
    // - Precio: double - Precio del circuito.
    /************************************************************************/
    Carrera(int IdCarrera, double Distancia, Fecha FechaCarrera, 
            string Poblacion, string Provincia, string Nombre, 
            int IdCircuito, double Precio);

    /************************************************************************/
    // Constructor que recibe una línea de texto
    // Inicializa un objeto Carrera a partir de una línea de texto.
    // Parámetros:
    // - linea: Línea de texto que contiene los datos de la carrera.
    // - delimitador: Carácter que separa los campos
    //                en la línea (por defecto es '*').
    /************************************************************************/
    Carrera(string linea, char delimitador = '*');

    /************************************************************************/
    // Método para obtener el IdCarrera
    // Devuelve: int - El identificador de la carrera.
    /************************************************************************/
    int GetIdCarrera() const;

    /************************************************************************/
    // Método para establecer el IdCarrera
    // Parámetros:
    // - IdCarrera: int - Nuevo identificador de la carrera.
    /************************************************************************/
    void SetIdCarrera(int IdCarrera);

    /************************************************************************/
    // Método para obtener la distancia
    // Devuelve: double - La distancia de la carrera.
    /************************************************************************/
    double GetDistancia() const;

    /************************************************************************/
    // Método para establecer la distancia
    // Parámetros:
    // - Distancia: double - Nueva distancia de la carrera.
    /************************************************************************/
    void SetDistancia(double Distancia);

    /************************************************************************/
    // Método para obtener la fecha de la carrera
    // Devuelve: Fecha - La fecha de celebración de la carrera.
    /************************************************************************/
    Fecha GetFechaCarrera() const;

    /************************************************************************/
    // Método para establecer la fecha de la carrera
    // Parámetros:
    // - FechaCarrera: Fecha - Nueva fecha de celebración de la carrera.
    /************************************************************************/
    void SetFechaCarrera(Fecha FechaCarrera);

    /************************************************************************/
    // Método para obtener la población
    // Devuelve: string - El lugar donde se celebra el evento.
    /************************************************************************/
    string GetPoblacion() const;

    /************************************************************************/
    // Método para establecer la población
    // Parámetros:
    // - Poblacion: string - Nuevo lugar donde se celebra el evento.
    /************************************************************************/
    void SetPoblacion(string Poblacion);

    /************************************************************************/
    // Método para obtener la provincia
    // Devuelve: string - La provincia donde se celebra el evento.
    /************************************************************************/
    string GetProvincia() const;

    /************************************************************************/
    // Método para establecer la provincia
    // Parámetros:
    // - Provincia: string - Nueva provincia donde se celebra el evento.
    /************************************************************************/
    void SetProvincia(string Provincia);

    /************************************************************************/
    // Método para obtener el nombre del evento
    // Devuelve: string - El nombre del evento.
    /************************************************************************/
    string GetNombre() const;

    /************************************************************************/
    // Método para establecer el nombre del evento
    // Parámetros:
    // - Nombre: string - Nuevo nombre del evento.
    /************************************************************************/
    void SetNombre(string Nombre);

    /************************************************************************/
    // Método para obtener el IdCircuito
    // Devuelve: int - El código de circuito.
    /************************************************************************/
    int GetIdCircuito() const;

    /************************************************************************/
    // Método para establecer el IdCircuito
    // Parámetros:
    // - IdCircuito: int - Nuevo código de circuito.
    /************************************************************************/
    void SetIdCircuito(int IdCircuito);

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
    //Parametros: bool - Detalle; Si el valor es true, imprime el tipo de
    //            carrera
    // Devuelve:
    //      Un string que representa todos los campos de la carrera.
    /************************************************************************/
    string ToString(bool Detalle = false) const;

    /************************************************************************/
    // Operadores
    /************************************************************************/
    
    // OPERADORES LÓGICOS 

    // Compara si dos objetos Carrera son iguales por su IdSocio.
    // Parámetros:
    //      otro: Otro objeto Carrera para comparar.
    // Devuelve:
    //      true si los IdCarrera son idénticos, false en caso contrario.
    bool operator==(const Carrera& otro) const;

    // Compara si dos objetos Carrera son diferentes por su IdSocio.
    // Parámetros:
    //      otro: Otro objeto Carrera para comparar.
    // Devuelve:
    //      true si los IdCarrera son diferentes, false en caso contrario.
    bool operator!=(const Carrera& otro) const;

    /*************************************************************************/
    /*************************************************************************/
    // CLASE CARRERA - OPERADORES DE FLUJO
    /*************************************************************************/
    /*************************************************************************/

    /*************************************************************************/
    /*************************************************************************/
    // Operador de extracción (>>)
    // Lee los datos de una carrera desde un flujo de entrada.
    // Parámetros:
    // - flujo: Referencia al flujo de entrada (istream).
    // - carrera: Referencia al objeto Carrera donde se almacenarán los datos.
    //
    // Funcionamiento:
    // 1. Lee una línea completa del flujo usando getline.
    // 2. Utiliza la misma lógica que el constructor que recibe string:
    //    - Busca el delimitador '*' en cada campo.
    //    - Extrae cada campo secuencialmente.
    //    - Convierte los datos al tipo apropiado.
    //    - Elimina espacios extremos de cada campo.
    // 3. Retorna la referencia al flujo para permitir encadenamiento.
    //
    // Precondiciones: El flujo debe estar abierto y contener datos válidos.
    // Postcondiciones: El objeto carrera contiene los datos leídos del flujo.
    /************************************************************************/
    friend istream & operator>>(istream& flujo, Carrera& carrera);

    /************************************************************************/
    /************************************************************************/
    // Operador de inserción (<<)
    // Escribe los datos de una carrera en un flujo de salida.
    // Parámetros:
    // - flujo: Referencia al flujo de salida (ostream).
    // - carrera: Referencia constante al objeto Carrera a escribir.
    //
    // Funcionamiento:
    // 1. Escribe cada campo del objeto separado por el delimitador '*'.
    // 2. Mantiene el mismo formato que se espera para la lectura.
    // 3. Utiliza el operador << de la clase Fecha para FechaCarrera.
    // 4. Termina con el delimitador final.
    //
    // Precondiciones: El flujo debe estar abierto para escritura.
    // Postcondiciones: Los datos de la carrera se escriben en el flujo.
    /************************************************************************/
    friend ostream & operator<<(ostream& flujo, const Carrera& carrera);


};

/************************************************************************/
/************************************************************************/

#endif