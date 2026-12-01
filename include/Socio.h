/***************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN 
//
//
// Fichero: Socio.h 
// Definiciones en: Socio.cpp
//
/***************************************************************************/

#ifndef SOCIO_H
#define SOCIO_H

#include <string>
#include <iostream>
#include "Fecha.h"

using namespace std;

/***************************************************************************/
/***************************************************************************/
// Clase Socio
// Gestiona la información de cada socio inscrito al circuito.
class Socio {
private:
    int id_socio;          
    string dni;             
    string nombre;         
    string apellidos;  
    Fecha fecha_nacimiento;
    //PRE: tan solo se aceptan los valores H/M
    char sexo;             
    double limite;          
    double pagado;          

public:
    // CONSTRUCTOR POR DEFECTO
    // Se crea un objeto vacío
    Socio();

    // CONSTRUCTOR CON PARÁMETROS
    // Inicializa un objeto Socio con todos los campos.
    // Parámetros:
    //      id_socio: Número de socio.
    //      dni: Identificador del corredor.
    //      nombre: Nombre del corredor.
    //      apellidos: Apellidos del corredor.
    //      fecha_nacimiento: Fecha de nacimiento.
    //      sexo: Sexo del corredor (H o M).
    //      limite: Máxima cantidad que se puede pagar.
    //      pagado: Cantidad pagada por inscripciones.
    Socio(int id_socio, string dni, string nombre, string apellidos,
          Fecha fecha_nacimiento, char sexo, double limite, double pagado);


    // CONSTRUCTOR QUE RECIBE UNA LÍNEA DE TEXTO
    // Inicializa un objeto Socio a partir de una línea de texto.
    // Parámetros:
    //      linea: Línea de texto que contiene los datos del socio.
    //      delimitador: Carácter que separa los campos en la línea.
    Socio(string linea, char delimitador = '*');

    // CONVIERTE EL OBJETO A UNA CADENA
    // Devuelve:
    //      Un string que representa todos los campos del socio.
    string ToString() const;

    // MÉTODOS GET
    
    int GetIdSocio() const;

    string GetDni() const;

    string GetNombre() const;

    string GetApellidos() const;

    Fecha GetFechaNacimiento() const;

    char GetSexo() const;

    double GetLimite() const;

    double GetPagado() const;

    // MÉTODOS SET

    // Establece el ID del socio.
    // Parámetros:
    //      nuevo_id: Nuevo ID a asignar al socio.
    void SetIdSocio(int nuevo_id);
    
    // Establece el DNI del socio.
    // Parámetros:
    //      nuevo_dni: Nuevo DNI a asignar al socio.
    void SetDni(string nuevo_dni);
    
    // Establece el nombre del socio.
    // Parámetros:
    //      nuevo_nombre: Nuevo nombre a asignar al socio.
    void SetNombre(string nuevo_nombre);

    // Establece los apellidos del socio.
    // Parámetros:
    //      nuevos_apellidos: Nuevos apellidos a asignar al socio.
    void SetApellidos(string nuevos_apellidos);

    // Establece la fecha de nacimiento del socio.
    // Parámetros:
    //      nueva_fecha: Nueva fecha de nacimiento a asignar al socio.
    void SetFechaNacimiento(Fecha nueva_fecha);

    // Establece el sexo del socio.
    // Parámetros:
    //      nuevo_sexo: Nuevo sexo a asignar al socio.
    void SetSexo(char nuevo_sexo);

    // Establece el límite de pago del socio.
    // Parámetros:
    //      nuevo_limite: Nuevo límite a asignar al socio.
    void SetLimite(double nuevo_limite);

    // Establece la cantidad pagada por el socio.
    // Parámetros:
    //      nueva_cantidad: Nueva cantidad pagada a asignar al socio.
    void SetPagado(double nueva_cantidad);

    /************************************************************************/
    // Operadores
    /************************************************************************/
    
    // OPERADORES LÓGICOS 

    // Compara si dos objetos Socio son iguales por su IdSocio.
    // Parámetros:
    //      otro: Otro objeto Socio para comparar.
    // Devuelve:
    //      true si los IdSocio son idénticos, false en caso contrario.
    bool operator==(const Socio& otro) const;

    // Compara si dos objetos Socio son diferentes por su IdSocio.
    // Parámetros:
    //      otro: Otro objeto Socio para comparar.
    // Devuelve:
    //      true si los IdSocio son diferentes, false en caso contrario.
    bool operator!=(const Socio& otro) const;

    /*********************************************************************/
    /*********************************************************************/
    // CLASE SOCIO - OPERADORES DE FLUJO
    /*********************************************************************/
    /*********************************************************************/

    /*********************************************************************/
    /*********************************************************************/
    // Operador de extracción (>>)
    // Lee los datos de un socio desde un flujo de entrada.
    // Parámetros:
    // - flujo: Referencia al flujo de entrada (istream).
    // - socio: Referencia al objeto Socio donde se almacenarán los datos.
    //
    // Funcionamiento:
    // 1. Lee una línea completa del flujo usando getline.
    // 2. Utiliza la misma lógica que el constructor que recibe string:
    //    - Busca el delimitador '*' en cada campo.
    //    - Extrae cada campo secuencialmente.
    //    - Convierte los datos al tipo apropiado.
    //    - Elimina espacios extremos de cada campo.
    // 3. Extrae los siguientes campos en orden:
    //    - id_socio (convertido a int)
    //    - dni (string)
    //    - nombre (string)
    //    - apellidos (string)
    //    - fecha_nacimiento (string)
    //    - sexo (char, extrayendo solo el primer carácter)
    //    - limite (convertido a double)
    //    - pagado (convertido a double)
    // 4. Devuelve la referencia al flujo para permitir encadenamiento.
    //
    // PRE: El flujo debe estar abierto y contener datos válidos.
    // POST: El objeto socio contiene los datos leídos del flujo.
    /*********************************************************************/
    friend istream & operator>>(istream & flujo, Socio & socio);
    
    /*********************************************************************/
    /*********************************************************************/
    // Operador de inserción (<<)
    // Escribe los datos de un socio en un flujo de salida.
    // Parámetros:
    // - flujo: Referencia al flujo de salida (ostream).
    // - socio: Referencia constante al objeto Socio a escribir.
    //
    // Funcionamiento:
    // 1. Escribe cada campo del objeto separado por el delimitador '*'.
    // 2. Mantiene el mismo formato que se espera para la lectura.
    // 3. Escribe los campos en el siguiente orden:
    //    - id_socio, dni, nombre, apellidos, fecha_nacimiento, sexo, limite,
    //                pagado
    // 4. Termina con el delimitador final para el campo sexo y sin delimitador
    //    para el último campo (pagado).
    //
    // PRE: El flujo debe estar abierto para escritura.
    // POST: Los datos del socio se escriben en el flujo.
    /*********************************************************************/
    friend ostream & operator<<(ostream & flujo, const Socio & socio);
};

#endif