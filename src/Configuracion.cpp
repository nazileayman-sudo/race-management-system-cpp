/***************************************************************************/
/***************************************************************************/
// FICHERO: Configuracion.cpp
// Contiene la definicion de la clase Configuracion para el manejo del
// fichero de configuración de la aplicación de inscripciones.
//
// MP_Proyecto
/***************************************************************************/
/***************************************************************************/

#include <iomanip>
#include "Configuracion.h"
#include "utils.h"
#include <fstream>
#include <sstream>

const string Configuracion::CABECERA_SOCIOS = "SOCIOS";
const string Configuracion::CABECERA_CARRERAS = "CARRERAS";
const string Configuracion::CABECERA_PARTICIPACIONES = "PARTICIPACIONES";
const string Configuracion::CABECERA_NOMBRE = "NOMBRE_CLUB";

const char Configuracion::CAR_COMENTARIO = '#';

const string Configuracion::CABECERA_CONFIGURACION = "INSCRIPCIONES";

/***************************************************************************
// Constructor por defecto
// Inicializa todos los campos con valores vacíos y marca la configuración
// como no válida.
//
// PRE: Ninguna
// POST: Objeto inicializado con valores por defecto
***************************************************************************/
Configuracion::Configuracion() :
    nombre_club(""),
    fichero_socios(""),
    fichero_carreras(""),
    fichero_participaciones("")
{}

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
Configuracion::Configuracion(const string & nombre_fichero)
{
    ifstream fi(nombre_fichero);

    if (fi.is_open()) {
        LeeFlujoConfiguracion(fi);
        fi.close();
    }  
} 

/***************************************************************************
// Metodo: EsValida
// Devuelve si la configuración fue leída correctamente.
//
// Devuelve: bool - true si la configuración es válida, false en caso 
// contrario
***************************************************************************/
bool Configuracion::EsValida() const
{
    // Consideramos válida la configuración si TODOS los campos tienen datos
    return (!nombre_club.empty() &&
            !fichero_socios.empty() &&
            !fichero_carreras.empty() &&
            !fichero_participaciones.empty());
}

/***************************************************************************
// Consultor: GetNombreClub
// Devuelve el nombre del club.
//
// Devuelve: string - Nombre del club
// PRE: La configuración debe ser válida
***************************************************************************/
string Configuracion::GetNombreClub() const
{
    return nombre_club;
}

/***************************************************************************
// Metodo: GetNombreSocios
// Devuelve el nombre del fichero de socios.
//
// Devuelve: string - Nombre del fichero de socios
// PRE: La configuración debe ser válida
***************************************************************************/
string Configuracion::GetNombreSocios() const
{
    return fichero_socios;
}

/***************************************************************************
// Metodo: GetNombreCarreras
// Devuelve el nombre del fichero de carreras.
//
// Devuelve: string - Nombre del fichero de carreras  
// PRE: La configuración debe ser válida
    ***************************************************************************/
string Configuracion::GetNombreCarreras() const
{
    return fichero_carreras;
}

/***************************************************************************
// Metodo: GetNombreParticipaciones
// Devuelve el nombre del fichero de participaciones.
//
// Devuelve: string - Nombre del fichero de participaciones
// PRE: La configuración debe ser válida
***************************************************************************/
string Configuracion::GetNombreParticipaciones() const
{
    return fichero_participaciones;
}

/***************************************************************************
// Método: SetNombreClub
// Establece el nombre del club.
//
// Parámetros:
//   - nombre: string con el nombre del club
***************************************************************************/
void Configuracion::SetNombreClub(const string & nombre)
{
    nombre_club = nombre;
}

/***************************************************************************
// Método: SetNombreSocios
// Establece el nombre del fichero de socios.
//
// Parámetros:
//   - nombre: string con el nombre del fichero de socios
***************************************************************************/
void Configuracion::SetNombreSocios(const string & nombre)
{
    fichero_socios = nombre;
}

/***************************************************************************
// Método: SetNombreCarreras
// Establece el nombre del fichero de carreras.
//
// Parámetros:
//   - nombre: string con el nombre del fichero de carreras
***************************************************************************/
void Configuracion::SetNombreCarreras(const string & nombre)
{
    fichero_carreras = nombre;
}

/***************************************************************************
// Método: SetNombreParticipaciones
// Establece el nombre del fichero de participaciones.
//
// Parámetros:
//   - nombre: string con el nombre del fichero de participaciones
***************************************************************************/
void Configuracion::SetNombreParticipaciones(const string & nombre)
{
    fichero_participaciones = nombre;
}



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
void Configuracion::EscribirConfiguracion(const string & fichero) const
{
    // Solo escribe si hay datos definidos
    if (EsValida()) {
        
        ofstream fo(fichero);

        if (fo.is_open()) {
            fo << CABECERA_CONFIGURACION << endl;
            fo << CAR_COMENTARIO 
               << " Ficheros de datos de la aplicacion para el registro y" <<
                    "control" << endl;
            fo << CAR_COMENTARIO 
               << " de inscripciones de los socios de un Club" << endl;
            fo << CAR_COMENTARIO << " PROYECTO MP 2024-2025" << endl;
            fo << CAR_COMENTARIO << endl;

            fo << (*this);

            fo.close();
        }
    }
}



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
void Configuracion::LeerConfiguracion(const string & fichero)
{
    ifstream fi(fichero);

    if (fi.is_open()) {
        LeeFlujoConfiguracion(fi);
        fi.close();
    }

}

/***************************************************************************
// Método: ToString
// Serializa la configuración a string para visualización.
//
// Devuelve: string con la representación formateada de la configuración
//
// Funcionamiento:
// Crea una representación legible con etiquetas y valores alineados.
***************************************************************************/
string Configuracion::ToString() const
{
    ostringstream oss;

    const int ANCHO = 30;

    oss << setw(ANCHO) << left << "CLUB:" 
        << nombre_club << endl;
    oss << setw(ANCHO) << left << "Socios:" 
        << fichero_socios << endl;
    oss << setw(ANCHO) << left << "Carreras:" 
        << fichero_carreras << endl;
    oss << setw(ANCHO) << left << "Participaciones:" 
        << fichero_participaciones << endl;

    return oss.str();
}

/***************************************************************************
// Operador de inserción (<<)
// Permite escribir la configuración usando oss << configuracion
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
ostream & operator<<(ostream & os, const Configuracion & conf)
{
    const int ANCHO = 30;

    os << setw(ANCHO) << left << Configuracion::CABECERA_NOMBRE 
       << conf.nombre_club << endl;
    os << setw(ANCHO) << left << Configuracion::CABECERA_SOCIOS 
       << conf.fichero_socios << endl;
    os << setw(ANCHO) << left << Configuracion::CABECERA_CARRERAS 
       << conf.fichero_carreras << endl;
    os << setw(ANCHO) << left 
       << Configuracion::CABECERA_PARTICIPACIONES 
       << conf.fichero_participaciones << endl;

    return os;
}




/***************************************************************************
// Operador de extracción (>>)
// Permite leer la configuración usando ssi >> configuracion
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
istream & operator>>(istream & is, Configuracion & conf)
{
    string cabecera;
    string datoo;

    for (int i = 0; i < 4; i++) {
        is >> cabecera;

        getline(is, datoo);
        datoo = EliminaEspaciosExtremos(datoo);

        if (cabecera == Configuracion::CABECERA_NOMBRE) {
            conf.nombre_club = datoo;
        }
        else if (cabecera == Configuracion::CABECERA_SOCIOS) {
            conf.fichero_socios = datoo;
        }
        else if (cabecera == Configuracion::CABECERA_CARRERAS) {
            conf.fichero_carreras = datoo;
        }
        else if (cabecera == Configuracion::CABECERA_PARTICIPACIONES) {
            conf.fichero_participaciones = datoo;
        }
    }

    return is;
}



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
void Configuracion::LeeFlujoConfiguracion(istream & is)
{
    string linea;

    getline(is, linea);

    if (linea == CABECERA_CONFIGURACION) {
        while (is.peek() == CAR_COMENTARIO) {
            getline(is, linea);
        }
        is >> (*this);
    }
}

