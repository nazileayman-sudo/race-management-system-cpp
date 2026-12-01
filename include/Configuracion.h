/***************************************************************************/
/***************************************************************************/
// FICHERO: Configuracion.h
// Contiene la declaración de la clase Configuracion para el manejo del
// fichero de configuración de la aplicación de inscripciones.
//
// MP_Proyecto
/***************************************************************************/
/***************************************************************************/

#ifndef CONFIGURACION_H
#define CONFIGURACION_H

#include <iostream>
#include <string>

using namespace std;

/***************************************************************************/
/***************************************************************************/
// CLASE CONFIGURACION
//
// Encapsula la información de configuración necesaria para ejecutar
// la aplicación de gestión de inscripciones.
//
// La información se lee desde un fichero de configuración que tiene
// el siguiente formato:
// - Primera línea: "INSCRIPCIONES" 
// - Líneas de comentarios que empiezan por '#' (opcionales)
// - Cuatro parejas etiqueta-valor:
//   * NOMBRE_CLUB <nombre del club>
//   * SOCIOS <nombre fichero socios>
//   * CARRERAS <nombre fichero carreras>
//   * PARTICIPACIONES <nombre fichero participaciones>
/***************************************************************************/
/***************************************************************************/

class Configuracion {
private:
    /*********************************************************************/
    // CAMPOS DE CLASE
    /*********************************************************************/
    
    string nombre_club;              // Nombre del club de atletismo
    string fichero_socios;           // Nombre del fichero de socios
    string fichero_carreras;         // Nombre del fichero de carreras  
    string fichero_participaciones;  // Nombre del fichero de participaciones

public:
    /*********************************************************************/
    // CONSTANTES PÚBLICAS DE CLASE
    /*********************************************************************/
    
    static const string CABECERA_CONFIGURACION;
    static const string CABECERA_NOMBRE;
    static const string CABECERA_SOCIOS;
    static const string CABECERA_CARRERAS;
    static const string CABECERA_PARTICIPACIONES;
    static const char   CAR_COMENTARIO;

    /*********************************************************************/
    // CONSTRUCTORES
    /*********************************************************************/
    
    /***************************************************************************
    // Constructor por defecto
    // Inicializa todos los campos con valores vacíos.
    //
    // PRE: Ninguna
    // POST: Objeto inicializado con valores por defecto
    ***************************************************************************/
    Configuracion();

    /***************************************************************************
    // Constructor que recibe el nombre del fichero de configuración
    // Lee la configuración desde el fichero especificado.
    //
    // Parámetros:
    //   - nombre_fichero: string con el nombre del fichero de configuración
    //
    // FORMATO:
    // 1. CABECERA
    // 2. COMENTARIOS
    // 3. DATOS EN ORDEN:
    //    NOMBRE_CLUB, SOCIOS, CARRERAS, PARTICIPACIONES
    //
    // PRE: El fichero debe existir y tener permisos de lectura
    ***************************************************************************/
    Configuracion(const string & nombre_fichero);

    /*********************************************************************/
    // MÉTODOS CONSULTORES
    /*********************************************************************/

    /***************************************************************************
    // Método: EsValida
    // Devuelve si la configuración fue leída correctamente.
    //
    // Devuelve: bool - true si la configuración es válida, false en caso 
    // contrario
    ***************************************************************************/
    bool EsValida() const;

    /***************************************************************************
    // Consultor: GetNombreClub
    // Devuelve el nombre del club.
    //
    // Devuelve: string - Nombre del club
    // PRE: La configuración debe ser válida
    ***************************************************************************/
    string GetNombreClub() const;

    /***************************************************************************
    // Método: GetNombreSocios
    // Devuelve el nombre del fichero de socios.
    //
    // Devuelve: string - Nombre del fichero de socios
    // PRE: La configuración debe ser válida
    ***************************************************************************/
    string GetNombreSocios() const;

    /***************************************************************************
    // Método: GetNombreCarreras
    // Devuelve el nombre del fichero de carreras.
    //
    // Devuelve: string - Nombre del fichero de carreras  
    // PRE: La configuración debe ser válida
    ***************************************************************************/
    string GetNombreCarreras() const;

    /***************************************************************************
    // Método: GetNombreParticipaciones
    // Devuelve el nombre del fichero de participaciones.
    //
    // Devuelve: string - Nombre del fichero de participaciones
    // PRE: La configuración debe ser válida
    ***************************************************************************/
    string GetNombreParticipaciones() const;

    /*********************************************************************/
    // MÉTODOS MODIFICADORES
    /*********************************************************************/

    /***************************************************************************
    // Método: SetNombreClub
    // Establece el nombre del club.
    //
    // Parámetros:
    //   - nombre: string con el nombre del club
    ***************************************************************************/
    void SetNombreClub(const string & nombre);

    /***************************************************************************
    // Método: SetNombreSocios
    // Establece el nombre del fichero de socios.
    //
    // Parámetros:
    //   - nombre: string con el nombre del fichero de socios
    ***************************************************************************/
    void SetNombreSocios(const string & nombre);

    /***************************************************************************
    // Método: SetNombreCarreras
    // Establece el nombre del fichero de carreras.
    //
    // Parámetros:
    //   - nombre: string con el nombre del fichero de carreras
    ***************************************************************************/
    void SetNombreCarreras(const string & nombre);

    /***************************************************************************
    // Método: SetNombreParticipaciones
    // Establece el nombre del fichero de participaciones.
    //
    // Parámetros:
    //   - nombre: string con el nombre del fichero de participaciones
    ***************************************************************************/
    void SetNombreParticipaciones(const string & nombre);

    /*********************************************************************/
    // MÉTODOS DE E/S
    /*********************************************************************/

    /***************************************************************************
    // Método: EscribirConfiguracion
    // Guarda la configuración en un fichero.
    //
    // Parámetros:
    //   - fichero: string con el nombre del fichero donde guardar
    //
    // Funcionamiento:
    // Solo escribe si la configuración es válida. Escribe la cabecera,
    // comentarios y utiliza el operador << para escribir los datos.
    //
    // PRE: La configuración debe ser válida
    // POST: El fichero contiene la configuración en el formato correcto
    ***************************************************************************/
    void EscribirConfiguracion(const string & fichero) const;

    /***************************************************************************
    // Método: LeerConfiguracion
    // Lee la configuración desde un fichero.
    //
    // Parámetros:
    //   - fichero: string con el nombre del fichero de configuración
    //
    // Funcionamiento:
    // Utiliza la misma lógica que el constructor que recibe string.
    // Si el fichero no es válido, reinicia todos los campos.
    //
    // PRE: El fichero debe existir y tener permisos de lectura
    // POST: Los campos se actualizan con los datos del fichero
    ***************************************************************************/
    void LeerConfiguracion(const string & fichero);

    /***************************************************************************
    // Método: ToString
    // Serializa la configuración a string para visualización.
    //
    // Devuelve: string con la representación formateada de la configuración
    //
    // Funcionamiento:
    // Crea una representación legible con etiquetas y valores alineados.
    ***************************************************************************/
    string ToString() const;

    /************************************************************************/
    /************************************************************************/
    // OPERADORES DE FLUJO
    /************************************************************************/
    /************************************************************************/

    /***************************************************************************
    // Operador de inserción (<<)
    // Permite escribir la configuración usando cout << configuracion
    //
    // Parámetros:
    //   - os: referencia al flujo de salida
    //   - conf: referencia constante al objeto Configuracion
    //
    // Devuelve: referencia al flujo para permitir encadenamiento
    //
    // Funcionamiento:
    // Escribe las cuatro parejas etiqueta-valor con formato alineado.
    ***************************************************************************/
    friend ostream & operator<<(ostream & os, const Configuracion & conf);

    /***************************************************************************
    // Operador de extracción (>>)
    // Permite leer la configuración usando cin >> configuracion
    //
    // Parámetros:
    //   - is: referencia al flujo de entrada
    //   - conf: referencia al objeto Configuracion a modificar
    //
    // Devuelve: referencia al flujo para permitir encadenamiento
    //
    // Funcionamiento:
    // Lee cuatro parejas etiqueta-valor y las asigna a los campos 
    // correspondientes según la etiqueta.
    ***************************************************************************/
    friend istream & operator>>(istream & is, Configuracion & conf);



private:
    
    /*********************************************************************/
    // MÉTODOS PRIVADOS AUXILIARES
    /*********************************************************************/

    /***************************************************************************
    // Método auxiliar: LeeFlujoConfiguracion
    // Recupera flujo configuración, comprobando formato y saltando comentarios.
    //
    // Parámetros:
    //   - is: referencia al flujo de entrada
    //
    // Funcionamiento:
    // 1. Lee la primera línea y verifica que sea "INSCRIPCIONES"
    // 2. Salta las líneas de comentarios (que empiezan por '#')
    // 3. Utiliza el operador >> para leer los datos
    ***************************************************************************/
    void LeeFlujoConfiguracion(istream & is);

};

#endif