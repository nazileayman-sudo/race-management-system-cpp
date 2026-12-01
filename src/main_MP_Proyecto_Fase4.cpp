/***************************************************************************/
/***************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
// 
// Fichero: main_MP_Proyecto_Fase4.cpp
//
// Función main del proyecto 
//
// Proyecto. FASE 04
//
/***************************************************************************/
/***************************************************************************/

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <cstring>

#include "Configuracion.h"

#include "utils.h"
#include "Fecha.h"

#include "Socio.h"
#include "Carrera.h"
#include "Circuito.h"
#include "Participacion.h"

#include "Socios.h"
#include "Carreras.h"
#include "Circuitos.h"
#include "Participaciones.h"

using namespace std;

/***************************************************************************/
/***************************************************************************/

string Cabecera (string titulo);

/***************************************************************************/
/***************************************************************************/

int main (int argc, char **argv)
{
    cout.setf(ios::fixed);		// Notación de punto fijo para los reales
	cout.setf(ios::showpoint);	// Mostrar siempre decimales


	cout << endl; 
	cout << "Hoy es " << Fecha().ToString(true) << endl; 
	cout << endl; 


	//......................................................................
	//......................................................................
	// Comprobar número y validez de argumentos

	if (argc != 2) {
		cerr << "Error: numero de argumentos incorrecto." << endl; 
		cerr << "Uso: " << argv[0] << " <fich.configuracion>" << endl; 
		cerr << endl; 		
		exit (1); 
	}

	if (!ExisteFichero(argv[1])) {
		cerr << "Error: el fichero " << argv[1] << " no puede abrire."<< endl; 
		exit (2); 
	}
	
	//......................................................................
	// Procesar fichero de configuración y obtener toda la información  
	// necesaria para la ejecución del programa. 

	Configuracion conf (argv[1]); 

	cout << Cabecera ("DATOS GENERALES EXTRAIDOS DEL FICHERO DE CONFIGURACION:");
	cout << endl; 	
	
	cout << "CLUB:            " << conf.GetNombreClub() << endl; 
	cout << "Socios:          " << conf.GetNombreSocios() << endl; 
	cout << "Carreras:        " << conf.GetNombreCarreras() << endl; 
	cout << "Participaciones: " << conf.GetNombreParticipaciones() << endl; 
	cout << endl; 
 

	if (!ExisteFichero(conf.GetNombreSocios())) {
		cerr << "Error: el fichero de socios " << conf.GetNombreSocios() 
		     << " no existe o no puede abrirse."<< endl; 
		cerr << endl;  
		exit (3); 
	}
	if (!ExisteFichero(conf.GetNombreCarreras())) {
		cerr << "Error: el fichero de carreras " << conf.GetNombreCarreras() 
		     << " no existe o no puede abrirse."<< endl; 
		cerr << endl;  
		exit (4); 
	}
	if (!ExisteFichero(conf.GetNombreParticipaciones())) {
		cerr << "Error: el fichero de participaciones " 
		     << conf.GetNombreParticipaciones() 
		     << " no existe o no puede abrirse."<< endl; 
		cerr << endl;  
		exit (5); 
	}
	

	//......................................................................
	//......................................................................
	// SOCIOS
	//......................................................................
	//......................................................................

	Socios coleccion_socios (conf.GetNombreSocios());

	cout << Cabecera ("SOCIOS: (" + conf.GetNombreSocios() + ")");
	cout << endl;

	cout << coleccion_socios.ToString() << endl; 
	cout << endl;

	cout << "Total socios = "<< setw(3) << coleccion_socios.Usados()
	     << endl; 
	cout << endl; 



	//......................................................................
	//......................................................................
	// CARRERAS
	//......................................................................
	//......................................................................
	 
	Carreras coleccion_carreras (conf.GetNombreCarreras());

	cout << Cabecera ("CARRERAS: (" + conf.GetNombreCarreras() + ")");
	cout << endl;

	cout << coleccion_carreras.ToString(true) << endl; 
	cout << endl;

	cout << "Total carreras = "<<setw(3)<< coleccion_carreras.Usados() << endl; 
	cout << endl; 



	//......................................................................
	//......................................................................
	// PARTICIPACIONES
	//......................................................................
	//......................................................................
	 
	Participaciones coleccion_participaciones(conf.GetNombreParticipaciones());

	cout << Cabecera ("PARTICIPACIONES: (" + 
		              conf.GetNombreParticipaciones() + ")");
	cout << endl;

	cout << coleccion_participaciones.ToString() << endl; 
	cout << endl;

	cout << "Total participaciones = " 
	     << setw(3)  << coleccion_participaciones.Usados() << endl; 
	cout << endl; 

	return 0;
}

/***************************************************************************/
/***************************************************************************/

string Cabecera (string titulo)
{
        const int TAM = 100;
        char caracter[TAM];

        memset (caracter, '-', TAM-1);
        caracter[TAM-1] = '\0';

        string cad_guiones (caracter);

        string cad;

        cad = cad + cad_guiones + "\n";
        cad = cad + titulo + "\n";
        cad = cad + cad_guiones + "\n";

        return cad;
}

/***************************************************************************/
/***************************************************************************/