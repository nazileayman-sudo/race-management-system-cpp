/***************************************************************************/
/***************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
// 
// Fichero: ActualizaGastoEnParticipaciones.cpp
//
// El programa recibe el fichero de configuración correspondiente
// y el nombre del fichero "socios-actualizados" a crear
//
// El programa calcula lo que debe pagar realmente cada socio
// y luego actualiza su información, creando un nuevo fichero de datos
// con dicha información
//
// Proyecto. FASE 05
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

/************************************************************************/
// Comprueba si un socio tiene al menos una participación registrada.
// Parámetros:
//   id_socio  - ID del socio a comprobar.
//   part  - Colección de participaciones.
// Devuelve: true si tiene participaciones, false si no.
/************************************************************************/
bool TieneParticipaciones(int id_socio, const Participaciones & part);

/************************************************************************/
// Comprueba si un socio está inscrito en un circuito determinado.
// Parámetros:
//   id_socio     - ID del socio a comprobar.
//   id_circuito  - ID del circuito en cuestión.
//   part     - Colección de participaciones.
// Devuelve: true si está inscrito, false si no.
/************************************************************************/
bool EstaInscritoEnCircuito(int id_socio,
                            int id_circuito,
                            const  Participaciones & part);

/***************************************************************************/
/***************************************************************************/

int main (int argc, char **argv)
{
    cout.setf(ios::fixed);		// Notación de punto fijo para los reales
	cout.setf(ios::showpoint);	// Mostrar siempre decimales
    cout << setprecision(2);

	cout << endl; 
	cout << "Hoy es " << Fecha().ToString(true) << endl; 
	cout << endl; 

	/************************************************************************/
	/************************************************************************/
	// Comprobamos el número y validez de los argumentos

	if (argc != 3) {
		cerr << "Error: numero de argumentos incorrecto." << endl; 
		cerr << "Uso: " << argv[0] << " <fich.configuracion>"
			 << " <fich.socios_nuevo>" << endl; 
		cerr << endl; 		
		exit (1); 
	}

	if (!ExisteFichero(argv[1])) {
		cerr << "Error: el fichero " << argv[1] << " no puede abrirse."
		     << endl; 
		exit (2); 
	}

	/************************************************************************/
	// Procesamos el fichero de configuración
	Configuracion conf (argv[1]); 

	cout << Cabecera ("DATOS GENERALES EXTRAIDOS DE LA CONFIGURACION:");
	cout << endl; 	
	
	cout << "CLUB:            " << conf.GetNombreClub() << endl; 
	cout << "Socios:          " << conf.GetNombreSocios() << endl; 
	cout << "Carreras:        " << conf.GetNombreCarreras() << endl; 
	cout << "Participaciones: " << conf.GetNombreParticipaciones() << endl; 
	cout << endl; 

    // Verificamos el archivo de configuracion
	if (!ExisteFichero(conf.GetNombreSocios())) {
		cerr << "Error: el fichero de socios " << conf.GetNombreSocios() 
		     << " no existe o no puede abrirse."<< endl; 
		cerr << endl;  
		exit (4); 
	}

	if (!ExisteFichero(conf.GetNombreCarreras())) {
		cerr << "Error: el fichero de carreras " << conf.GetNombreCarreras() 
		     << " no existe o no puede abrirse."<< endl; 
		cerr << endl;  
		exit (5); 
	}

	if (!ExisteFichero(conf.GetNombreParticipaciones())) {
		cerr << "Error: el fichero de participaciones " 
		     << conf.GetNombreParticipaciones() 
		     << " no existe o no puede abrirse."<< endl; 
		cerr << endl;  
		exit (6); 
	}

    // Verificar si el archivo de salida ya existe
    if (ExisteFichero(argv[2])) {
        char respuesta;

        cout << "AVISO: el fichero resultante (" << argv[2] 
             << ") ya existe." << endl;
        cout << "¿Quiere sustituir su contenido (S/N)? : ";

        cin >> respuesta;

        if (respuesta != 'S'  && respuesta != 's') {
            cerr << "Operación cancelada." << endl;
            exit(7);
        }
    }

	//......................................................................
	//......................................................................
	// SOCIOS
	//......................................................................
	//......................................................................

	Socios coleccion_socios (conf.GetNombreSocios());

	cout << Cabecera ("SOCIOS: (" + conf.GetNombreSocios() + ")");
	cout << endl;

	cout << MarcoLinea('-');
	cout << coleccion_socios.ToString() << endl; 
	cout << MarcoLinea('-') << endl;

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

	cout << MarcoLinea('-');
	cout << coleccion_carreras.ToString(true) << endl; 
	cout << MarcoLinea('-') << endl;

	cout << "Total carreras = "<<setw(3)<< coleccion_carreras.Usados() 
	     << endl; 
	cout << endl; 

	//......................................................................
	//......................................................................
	// PARTICIPACIONES
	//......................................................................
	//......................................................................
	 
	Participaciones coleccion_participaciones(
		conf.GetNombreParticipaciones());

	cout << Cabecera ("PARTICIPACIONES: (" + 
		              conf.GetNombreParticipaciones() + ")");
	cout << endl;

	cout << MarcoLinea('-');
	cout << coleccion_participaciones.ToString() << endl; 
	cout << MarcoLinea('-') << endl;

	cout << "Total participaciones = " 
	     << setw(3)  << coleccion_participaciones.Usados() << endl; 
	cout << endl; 

	//......................................................................
	//......................................................................
	// CIRCUITOS
	//......................................................................
	//......................................................................
		
	Circuitos los_circuitos(coleccion_carreras);

	cout << Cabecera("CIRCUITOS:");
	cout << endl;
	cout << MarcoLinea('-');
	cout << los_circuitos.ToString() << endl;
	cout << MarcoLinea('-') << endl;
	cout << "Circuitos = " << setw(3) << los_circuitos.TotalUtilizados() 
		 << endl;
	cout << endl;

	cout << Cabecera ("CIRCUITOS CON DETALLE:");
	cout << endl;
	for (int i = 1; i<los_circuitos.TotalUtilizados() + 1; i++) {
		Circuito el_circuito_i = los_circuitos(i);
		int el_id_circuito_i = el_circuito_i.GetIdCircuito();

		Carreras carreras_circuito_i =
			coleccion_carreras.GetCarrerasPorCircuito (el_id_circuito_i);

		cout << "\nCIRCUITO = " << el_circuito_i.ToString(false) << endl;
		cout << "Compuesto por = " << setw(3)
			 << carreras_circuito_i.Usados() - 1
			 << " carreras." << endl;
		cout << "\n" << MarcoLinea('-');
		cout << carreras_circuito_i.ToString(false);
		cout << MarcoLinea('-') << endl;
	} // for i
	cout << endl;
	cout << endl;
	
    //..................................................................
    // CALCULAR Y ACTUALIZAR GASTOS PARA CADA SOCIO
    //..................................................................
    
    int a_pagar = 0;

    // recorremos la coleccion de socios
    for (int i = 1; i <= coleccion_socios.Usados(); i++) {
        const Socio & socio = coleccion_socios[i];
        int id_socio_actual = socio.GetIdSocio();

        // Comprobamos si el socio tiene alguna participacion
        bool tiene_part = TieneParticipaciones(id_socio_actual,
        											coleccion_participaciones);

        if (tiene_part) {
            double total_socio = 0.0;

            cout << "Socio " << setw(3) << id_socio_actual << ": " 
                 << socio.ToString();

            // recorremos participaciones
            for (int j = 1; j <= coleccion_participaciones.Usados(); j++) {
                const Participacion & participacion = 
                    							coleccion_participaciones[j];

                // si tiene el mismo IdSocio, comenzamos a trabajar
                if (participacion.GetIdSocio() == id_socio_actual) {
                    int el_id_carrera = participacion.GetIdCarrera();

                    // recorremos las carreras
                    for (int k = 1; k <= coleccion_carreras.Usados(); k++) {
                        const Carrera & carrera = coleccion_carreras[k];

                        //si la carrera tiene el mismo ID, comenzamos a trabajar
                        if (carrera.GetIdCarrera() == el_id_carrera) {
                        	// recogemos el id circuito
                            int id_circuito = carrera.GetIdCircuito();
                            double gasto_carrera = 0.0;

                            cout << "        Carrera = " << setw(3) 
                                 << el_id_carrera << " - Circuito = " 
                                 << setw(3) << id_circuito;

                            // ES CIRCUITO
                            if (id_circuito == el_id_carrera) {
                            	// si es circuito, paga el precio completo
                                gasto_carrera = carrera.GetPrecio();

                                cout << "  ES CIRCUITO. ACUMULA " 
                                     << fixed << setprecision(2) 
                                     << gasto_carrera << endl;

                                total_socio += gasto_carrera;
                            }
                            // NO ES PARTE DE CIRCUITO
                            else if (id_circuito == 0) {
                            	// si no es parte, paga el precio de la 
                            	// carrera individual
                                gasto_carrera = carrera.GetPrecio();

                                cout << "  NO ES CIRCUITO. NO ES "
                                     << "PARTE DE CIRCUITO. "
                                     << "ACUMULA " 
                                     << fixed << setprecision(2) 
                                     << gasto_carrera << endl;

                                total_socio += gasto_carrera;
                            }
                            // ES PARTE DE UN CIRCUITO
                            else {
                                cout << "  NO ES CIRCUITO. ES PARTE "
                                     << "DE UN CIRCUITO. ";

                                // si es parte de un circuito,
                                // VEREMOS SI ESTA INSCRITO O NO
                                // INSCRITO: no acumulará, pues ya ha pagado
                                //           por el circuito
                                // !INSCRITO: acumulara, pues no ha pagado por
                                //            el circuito

                               bool inscrito = EstaInscritoEnCircuito
                            		   (id_socio_actual,
                                       id_circuito,
                                       coleccion_participaciones);


                                if (inscrito) {
                                    cout << "ESTA INSCRITO EN EL "
                                         << "CIRCUITO. NO ACUMULA."
                                         << endl;
                                } else {
                                    gasto_carrera = carrera.GetPrecio();

                                    cout << "NO ESTA INSCRITO EN EL "
                                         << "CIRCUITO. ACUMULA " 
                                         << fixed << setprecision(2) 
                                         << gasto_carrera << endl;

                                    total_socio += gasto_carrera;
                                }
                            }
                        }
                    } // for k
                }
            } // for j

            // Determinamos el pago real y el saldo
            double limite = socio.GetLimite();

            double saldo = limite - socio.GetPagado();

            double gastado = (saldo <= total_socio) ? saldo :
            											  total_socio;

            double pagado = ((socio.GetPagado() + gastado) <= limite) ? 
                                (socio.GetPagado() + gastado) : limite;

            // saldo del socio tras actualizar
            saldo = limite - pagado;

            // Actualizamos el campo pagado del socio
            coleccion_socios[i].SetPagado(pagado);

            // Mostramos los totales del socio
            cout << "        TOTAL SOCIO : " 
                 << setw(8) << fixed << setprecision(2) 
                 << total_socio << endl;
            cout << endl;
            cout << "        PAGADO = " 
                 << setw(8) << fixed << setprecision(2) << pagado
                 << "  GASTADO = " 
                 << setw(8) << fixed << setprecision(2) << gastado
                 << "  SALDO = " 
                 << setw(8) << fixed << setprecision(2) << saldo 
                 << endl;

            cout << endl;
        }
    } // for i

	//......................................................................
	// GUARDAR SOCIOS ACTUALIZADOS EN NUEVO ARCHIVO
	//......................................................................
	cout << Cabecera ("GUARDANDO DATOS ACTUALIZADOS");
	cout << endl;

	// Guardamos los socios actualizados en el nuevo archivo
	coleccion_socios.EscribirSocio(argv[2]);

	cout << "Socios (actualizacion): " << argv[2] << endl;
	cout << "Proceso completado exitosamente." << endl;
	cout << endl;

	//......................................................................
	// MOSTRAR SOCIOS ACTUALIZADOS
	//......................................................................
	cout << Cabecera ("SOCIOS: (" + string(argv[2]) + ")");
	cout << endl;

	cout << MarcoLinea('-');
	cout << coleccion_socios.ToString() << endl; 
	cout << MarcoLinea('-') << endl;

	cout << "Total socios = "<< setw(3) << coleccion_socios.Usados()
	     << endl; 
	cout << endl;

	return 0;
}

/***************************************************************************/
// Crea una cabecera decorativa con líneas y un título.
// Parámetros: titulo - el texto del título a mostrar
// Devuelve: string con la cabecera formateada
// PRE: titulo debe ser un string válido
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

/************************************************************************/
// Comprueba si un socio tiene al menos una participación registrada.
// Parámetros:
//   id_socio  - ID del socio a comprobar.
//   col_part  - Colección de participaciones.
// Devuelve: true si tiene participaciones, false si no.
/************************************************************************/
bool TieneParticipaciones(int id_socio, const Participaciones & part)
{
    bool tiene = false;
    int j = 1;

    while (j <= part.Usados() && !tiene) {
        if (part[j].GetIdSocio() == id_socio) {
            tiene = true;
        }
        j++;
    }

    return tiene;
}

/************************************************************************/
// Comprueba si un socio está inscrito en un circuito determinado.
// Parámetros:
//   id_socio     - ID del socio a comprobar.
//   id_circuito  - ID del circuito en cuestión.
//   col_part     - Colección de participaciones.
// Devuelve: true si está inscrito, false si no.
/************************************************************************/
bool EstaInscritoEnCircuito(int id_socio,
                            int id_circuito,
                            const  Participaciones & part)
{
    bool inscrito = false;
    int m = 1;

    while (m <= part.Usados() && !inscrito) {
        bool mismo_socio = part[m].GetIdSocio() == id_socio;
        bool misma_carrera = part[m].GetIdCarrera() == id_circuito;

        if (mismo_socio && misma_carrera) {
            inscrito = true;
        }

        m++;
    }

    return inscrito;
}
