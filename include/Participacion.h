/************************************************************************/
/************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero: Participacion.h
//
/************************************************************************/
/************************************************************************/

#ifndef PARTICIPACION_H
#define PARTICIPACION_H

#include <string>
#include <iostream>

using namespace std;

/************************************************************************/
/************************************************************************/
// Clase Participacion
// Representa la relación entre un socio y una carrera/evento.
//
// Propiedades:
// - IdSocio: int - Identificador del socio.
// - IdCarrera: int - Identificador de la carrera/evento.
// 
/************************************************************************/

class Participacion {
private:
    int IdSocio;   
    int IdCarrera;   

public:
    /************************************************************************/
    // Constructor por defecto
    /************************************************************************/
    Participacion();

    /************************************************************************/
    // Constructor con parámetros
    // Parámetros:
    // - IdSocio: int - Identificador del socio.
    // - IdCarrera: int - Identificador de la carrera/evento.
    /************************************************************************/
    Participacion(int IdSocio, int IdCarrera);

    /************************************************************************/
    // Constructor que recibe una línea de texto
    // Inicializa un objeto Participacion a partir de una línea de texto.
    // Parámetros:
    // - linea: Línea de texto que contiene los datos de la participación.
    // - delimitador: Carácter que separa los campos en la línea
    //                (es '*' por defecto).
    /************************************************************************/
    Participacion(string linea, char delimitador = '*');

    /************************************************************************/
    // Método ToString
    // Devuelve: string - Representación en string de la participación.
    /************************************************************************/
    string ToString() const;

    /************************************************************************/
    // Método para obtener el IdSocio
    // Devuelve: int - El identificador del socio.
    /************************************************************************/
    int GetIdSocio() const;

    /************************************************************************/
    // Método para establecer el IdSocio
    // Parámetros:
    // - IdSocio: int - Nuevo identificador del socio.
    /************************************************************************/
    void SetIdSocio(int IdSocio);

    /************************************************************************/
    // Método para obtener el IdCarrera
    // Devuelve: int - El identificador de la carrera/evento.
    /************************************************************************/
    int GetIdCarrera() const;

    /************************************************************************/
    // Método para establecer el IdCarrera
    // Parámetros:
    // - IdCarrera: int - Nuevo identificador de la carrera/evento.
    /************************************************************************/
    void SetIdCarrera(int IdCarrera);

    /************************************************************************/
    // OPERADORES LÓGICOS
    /************************************************************************/

    // Compara si dos objetos Participacion son iguales por su IdParticipacion.
    // Parámetros:
    //      otro: Otro objeto Participacion para comparar.
    // Devuelve:
    //      true si los IdParticipacion son idénticos, false en caso contrario.
    bool operator==(const Participacion& otro) const;


    // Compara si dos objetos Participacion son diferentes por su
    // IdParticipacion.
    // Parámetros:
    //      otro: Otro objeto Participacion para comparar.
    // Devuelve:
    //      true si los IdParticipacion son diferentes, false en caso contrario.
    bool operator!=(const Participacion& otro) const;

    /************************************************************************/
    /************************************************************************/
    // CLASE PARTICIPACION - OPERADORES DE FLUJO
    /************************************************************************/
    /************************************************************************/

    /************************************************************************/
    /************************************************************************/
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
    // 4. Retorna la referencia al flujo para permitir encadenamiento.
    //
    // PRE: El flujo debe estar abierto y contener datos válidos.
    // POST: El objeto participacion contiene los datos
    //                  leídos del flujo.
    /************************************************************************/
    friend istream & operator>>(istream& flujo, Participacion& participacion);

    /************************************************************************/
    /************************************************************************/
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
    /************************************************************************/
    friend ostream & operator<<(ostream& flujo,
                                const Participacion& participacion);

};

/************************************************************************/
/************************************************************************/

#endif 