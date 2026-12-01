/***************************************************************************/
/***************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN
//
//
// Fichero: carrera.cpp
//
/***************************************************************************/
/***************************************************************************/

#include "Carrera.h"
#include "utils.h"

/***************************************************************************/
/***************************************************************************/
// Constructor por defecto
// Se crea un objeto vacio
/***************************************************************************/
Carrera::Carrera()
    : IdCarrera(0), Distancia(0.0), FechaCarrera(),
      Poblacion("VOID"), Provincia("VOID"), Nombre("VOID"),
      IdCircuito(0), Precio(0.0) {}

/***************************************************************************/
/***************************************************************************/
// Constructor con parámetros
// Parámetros:
// - IdCarrera: int - Identificador de la carrera.
// - Distancia: double - Distancia de la carrera.
// - FechaCarrera: Fecha - Fecha de celebración de la carrera.
// - Poblacion: string - Lugar donde se celebra el evento.
// - Provincia: string - Provincia donde se celebra el evento.
// - Nombre: string - Nombre del evento.
// - IdCircuito: int - Código de circuito.
// Inicializa los datos con los valores proporcionados.
/***************************************************************************/
Carrera::Carrera(int IdCarrera, double Distancia, Fecha FechaCarrera, 
                 string Poblacion, string Provincia, string Nombre, 
                 int IdCircuito, double Precio) 
    : IdCarrera(IdCarrera), Distancia(Distancia), 
      FechaCarrera(FechaCarrera), Poblacion(Poblacion), 
      Provincia(Provincia), Nombre(Nombre), IdCircuito(IdCircuito) {}


/***************************************************************************/
/***************************************************************************/
// Constructor que recibe una línea de texto
// Inicializa un objeto Carrera a partir de una línea de texto.
// Parámetros:
// - linea: Línea de texto que contiene los datos de la carrera.
// - delimitador: Carácter que separa los campos
//                en la línea (por defecto es '*').
//
// Funcionamiento:
// 1. Inicializa una variable (tipo size_t) para la posición del delimitador.
// 2. Extrae el primer campo (IdCarrera) de la línea hasta el delimitador
//    y convertirlo a int.
// 3. Eliminar el campo extraído de la línea.
// 4. Repetir el proceso para cada campo siguiente:
//    - Extraer el campo (Distancia) y convertirlo a double.
//    - Extraer el campo (FechaCarrera) y crear un objeto Fecha a partir de él.
//    - Extraer los campos (Poblacion, Provincia, Nombre) como strings.
//    - Extraer el último campo (IdCircuito) y convertirlo a int.
// 5. Al finalizar, todos los datos del objeto Carrera estarán
//    inicializados con los valores extraídos de la línea.
// 
/***************************************************************************/
/************************************************************************/
Carrera::Carrera(string linea, char delimitador) {
    size_t pos = 0;

    // EXTRAER IdCarrera
    pos = linea.find(delimitador);
    IdCarrera = stoi(EliminaEspaciosExtremos(linea.substr(0, pos)));
    linea.erase(0, pos + 1);

    // EXTRAER Distancia
    pos = linea.find(delimitador);
    Distancia = stod(EliminaEspaciosExtremos(linea.substr(0, pos)));
    linea.erase(0, pos + 1);

    // EXTRAER FechaCarrera
    pos = linea.find(delimitador);
    FechaCarrera = Fecha(EliminaEspaciosExtremos(linea.substr(0, pos))); 
    linea.erase(0, pos + 1);

    // EXTRAER Poblacion
    pos = linea.find(delimitador);
    Poblacion = EliminaEspaciosExtremos(linea.substr(0, pos));
    linea.erase(0, pos + 1);

    // EXTRAER Provincia
    pos = linea.find(delimitador);
    Provincia = EliminaEspaciosExtremos(linea.substr(0, pos));
    linea.erase(0, pos + 1);

    // EXTRAER Nombre
    pos = linea.find(delimitador);
    Nombre = EliminaEspaciosExtremos(linea.substr(0, pos));
    linea.erase(0, pos + 1);

    // EXTRAER Precio
    pos = linea.find(delimitador);
    Precio = stod(EliminaEspaciosExtremos(linea.substr(0, pos)));
    linea.erase(0, pos + 1);

    // EXTRAER IdCircuito

    //Debemos eliminar el ultimo asterisco
    string IdCircuitoStr = EliminaEspaciosExtremos(linea);

    if (IdCircuitoStr.back() == delimitador) {
    IdCircuitoStr.pop_back();
    }

    IdCircuito = stoi(EliminaEspaciosExtremos(linea));
}

/***************************************************************************/
/***************************************************************************/
// Método ToString
// Devuelve:
//      Un string que representa todos los campos de la carrera.
//NOTA: Si se trata de un circuito, no imprimimos ni la fecha ni el precio
//      Según detalle, imprimiremos el tipo de carrera o no
/***************************************************************************/
string Carrera::ToString(bool Detalle) const {
    string resultado;
    string tipo_carrera;
    
    // Determinar el tipo de carrera
    if (IdCircuito == 0) {
        tipo_carrera = ""; // Carrera independiente
    } else if (IdCircuito == IdCarrera) {
        tipo_carrera = "CIRC" + to_string(IdCarrera); // Es un circuito
    } else {
        tipo_carrera = ">0" + to_string(IdCircuito); // Pertenece a un circuito
    }

    if (IdCircuito == IdCarrera) {
        if (Detalle) {
            resultado =
                "[ " +
                FormatInt(IdCarrera, 3) + " | " + 
                FormatString(Nombre, 51) + " | " + 
                FormatString(tipo_carrera, 6) + " | " +
                FormatString(" ", 7) + "    | " + 
                FormatDouble(Precio, 6, 2) +  " €" + " | " +
                FormatString(" ", 1) + "  | " +
                FormatString(Poblacion + " (" + Provincia + ")", 35) + " ]\n";
        }
    } else {
        if (Detalle) {
            resultado =
                "[ " +
                FormatInt(IdCarrera, 3) + " | " + 
                FormatString(Nombre, 51) + " | " + 
                FormatString(tipo_carrera, 6) + " | " +
                FormatDouble(Distancia, 7, 3) + " km | " + 
                FormatDouble(Precio, 6, 2) +  " €" + " | " +
                FormatString(FechaCarrera.ToString(true), 10) + " | " +
                FormatString(Poblacion + " (" + Provincia + ")", 35) + " ]\n";
        } else {
            resultado =
                "[ " +
                FormatInt(IdCarrera, 3) + " | " + 
                FormatString(Nombre, 51) + " | " + 
                FormatDouble(Distancia, 7, 3) + " km | " + 
                FormatDouble(Precio, 6, 2) +  " €" + " | " +
                FormatString(FechaCarrera.ToString(true), 10) + " | " +
                FormatString(Poblacion + " (" + Provincia + ")", 35) + " ]\n";
        }
    }

    return resultado;
}

/***************************************************************************/
/***************************************************************************/
// Método para obtener el IdCarrera
// Devuelve: int - El identificador de la carrera.
/***************************************************************************/
int Carrera::GetIdCarrera() const {
    return IdCarrera;
}


/***************************************************************************/
// Método para establecer el IdCarrera
// Parámetros:
// - IdCarrera: int - Nuevo identificador de la carrera.
// Establece el nuevo identificador de la carrera con el valor proporcionado.
/***************************************************************************/
void Carrera::SetIdCarrera(int Nuevo_IdCarrera) {
    IdCarrera = Nuevo_IdCarrera; 
}

/***************************************************************************/
// Método para obtener la distancia
// Devuelve: double - La distancia de la carrera.
/***************************************************************************/
double Carrera::GetDistancia() const {
    return Distancia;
}

/***************************************************************************/
// Método para establecer la distancia
// Parámetros:
// - Distancia: double - Nueva distancia de la carrera.
// Establece la nueva distancia de la carrera con el valor proporcionado.
/***************************************************************************/
void Carrera::SetDistancia(double Nuevo_Distancia) {
    Distancia = Nuevo_Distancia; 
}

/***************************************************************************/
// Método para obtener la fecha de la carrera
// Devuelve: Fecha - La fecha de celebración de la carrera.
/***************************************************************************/
Fecha Carrera::GetFechaCarrera() const {
    return FechaCarrera;
}

/***************************************************************************/
// Método para establecer la fecha de la carrera
// Parámetros:
// - FechaCarrera: Fecha - Nueva fecha de celebración de la carrera.
// Establece la nueva fecha de la carrera con el valor proporcionado.
/***************************************************************************/
void Carrera::SetFechaCarrera(Fecha Nuevo_FechaCarrera) {
    FechaCarrera = Nuevo_FechaCarrera;
}

/***************************************************************************/
// Método para obtener la población
// Devuelve: string - El lugar donde se celebra el evento.
/***************************************************************************/
string Carrera::GetPoblacion() const {
    return Poblacion;
}

/***************************************************************************/
// Método para establecer la población
// Parámetros:
// - Poblacion: string - Nuevo lugar donde se celebra el evento.
// Establece la nueva población con el valor proporcionado.
/***************************************************************************/
void Carrera::SetPoblacion(string Nuevo_Poblacion) {
    Poblacion = Nuevo_Poblacion;
}

/***************************************************************************/
// Método para obtener la provincia
// Devuelve: string - La provincia donde se celebra el evento.
/***************************************************************************/
string Carrera::GetProvincia() const {
    return Provincia;
}

/***************************************************************************/
// Método para establecer la provincia
// Parámetros:
// - Provincia: string - Nueva provincia donde se celebra el evento.
// Establece la nueva provincia con el valor proporcionado.
/***************************************************************************/
void Carrera::SetProvincia(string Nuevo_Provincia) {
    Provincia = Nuevo_Provincia; 
}

/***************************************************************************/
// Método para obtener el nombre del evento
// Devuelve: string - El nombre del evento.
/***************************************************************************/
string Carrera::GetNombre() const {
    return Nombre;
}

/***************************************************************************/
// Método para establecer el nombre del evento
// Parámetros:
// - Nombre: string - Nuevo nombre del evento.
// Establece el nuevo nombre del evento con el valor proporcionado.
/***************************************************************************/
void Carrera::SetNombre(string Nuevo_Nombre) {
    Nombre = Nuevo_Nombre; 
}

/***************************************************************************/
// Método para obtener el IdCircuito
// Devuelve: int - El código de circuito.
/***************************************************************************/
int Carrera::GetIdCircuito() const {
    return IdCircuito;
}

/***************************************************************************/
// Método para establecer el IdCircuito
// Parámetros:
// - IdCircuito: int - Nuevo código de circuito.
// Establece el nuevo código de circuito con el valor proporcionado.
/***************************************************************************/
void Carrera::SetIdCircuito(int Nuevo_IdCircuito) {
    IdCircuito = Nuevo_IdCircuito; 
}

/***************************************************************************/
/***************************************************************************/
// Método para obtener el Precio
// Devuelve: double - El precio del circuito.
/***************************************************************************/
double Carrera::GetPrecio() const {
    return Precio;
}

/***************************************************************************/
/***************************************************************************/
// Método para establecer el Precio
// Parámetros:
// - Precio: double - Nuevo precio del circuito.
// Establece el nuevo precio del circuito con el valor proporcionado.
/***************************************************************************/
void Carrera::SetPrecio(double Nuevo_Precio) {
    Precio = Nuevo_Precio; 
}

// OPERADORES LÓGICOS 

// Compara si dos objetos Carrera son iguales por su IdSocio.
// Parámetros:
//      otro: Otro objeto Carrera para comparar.
// Devuelve:
//      true si los IdCarrera son idénticos, false en caso contrario.
bool Carrera :: operator==(const Carrera& otro) const
{
    return (IdCarrera == otro.IdCarrera);
}

// Compara si dos objetos Carrera son diferentes por su IdSocio.
// Parámetros:
//      otro: Otro objeto Carrera para comparar.
// Devuelve:
//      true si los IdCarrera son diferentes, false en caso contrario.
bool Carrera :: operator!=(const Carrera& otro) const
{
    return !(*this == otro);
}

/***************************************************************************/
/***************************************************************************/
// CLASE CARRERA - OPERADORES DE FLUJO
/***************************************************************************/
/***************************************************************************/

/***************************************************************************/
/***************************************************************************/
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
// 3. Devuelve la referencia al flujo para permitir encadenamiento.
//
// PRE: El flujo debe estar abierto y contener datos válidos.
// POST: El objeto carrera contiene los datos leídos del flujo.
/***************************************************************************/
istream& operator>>(istream& flujo, Carrera& carrera) {
    string linea;
    if (getline(flujo, linea)) {
        size_t pos = 0;
        char delimitador = '*';
        
        // EXTRAER IdCarrera
        pos = linea.find(delimitador);
        carrera.IdCarrera = stoi(EliminaEspaciosExtremos(linea.substr(0, pos)));
        linea.erase(0, pos + 1);
        
        // EXTRAER Distancia
        pos = linea.find(delimitador);
        carrera.Distancia = stod(EliminaEspaciosExtremos(linea.substr(0, pos)));
        linea.erase(0, pos + 1);
        
        // EXTRAER FechaCarrera
        pos = linea.find(delimitador);
        carrera.FechaCarrera = Fecha
                                (EliminaEspaciosExtremos(linea.substr(0, pos))); 
        linea.erase(0, pos + 1);
        
        // EXTRAER Poblacion
        pos = linea.find(delimitador);
        carrera.Poblacion = EliminaEspaciosExtremos(linea.substr(0, pos));
        linea.erase(0, pos + 1);
        
        // EXTRAER Provincia
        pos = linea.find(delimitador);
        carrera.Provincia = EliminaEspaciosExtremos(linea.substr(0, pos));
        linea.erase(0, pos + 1);
        
        // EXTRAER Nombre
        pos = linea.find(delimitador);
        carrera.Nombre = EliminaEspaciosExtremos(linea.substr(0, pos));
        linea.erase(0, pos + 1);
        
        // EXTRAER Precio
        pos = linea.find(delimitador);
        carrera.Precio = stod(EliminaEspaciosExtremos(linea.substr(0, pos)));
        linea.erase(0, pos + 1);
        
        // EXTRAER IdCircuito
        string IdCircuitoStr = EliminaEspaciosExtremos(linea);
        if (IdCircuitoStr.back() == delimitador) {
            IdCircuitoStr.pop_back();
        }
        carrera.IdCircuito = stoi(EliminaEspaciosExtremos(IdCircuitoStr));
    }
    return flujo;
}

/***************************************************************************/
/***************************************************************************/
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
// PRE: El flujo debe estar abierto para escritura.
// POST: Los datos de la carrera se escriben en el flujo.
/***************************************************************************/
ostream& operator<<(ostream& flujo, const Carrera& carrera) {
    flujo << carrera.IdCarrera << "*"
          << carrera.Distancia << "*"
          << carrera.FechaCarrera << "*"
          << carrera.Poblacion << "*"
          << carrera.Provincia << "*"
          << carrera.Nombre << "*"
          << carrera.Precio << "*"
          << carrera.IdCircuito << "*";
    return flujo;
}

/***************************************************************************/


