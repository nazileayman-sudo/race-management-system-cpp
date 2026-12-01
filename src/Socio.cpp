/***************************************************************************/
// METODOLOGÍA DE LA PROGRAMACIÓN 
//
//
// Fichero: Socio.cpp
//
//
/***************************************************************************/

#include "Socio.h"
#include "utils.h"

using namespace std;

/***************************************************************************/
/***************************************************************************/
// Clase Socio
// Gestiona la información de cada socio inscrito al circuito.

// CONSTRUCTOR POR DEFECTO
// Se crea un objeto vacío
Socio::Socio() : id_socio(0), dni("VOID"), nombre("VOID"), apellidos("VOID"),
      fecha_nacimiento(), sexo('0'), limite(0.0),
      pagado(0.0){}

/***************************************************************************/
// Constructor con parámetros
// Inicializa un objeto Socio con todos los campos.
// Parámetros:
// - id_socio: Número de socio.
// - dni: Identificador del corredor.
// - nombre: Nombre del corredor.
// - apellidos: Apellidos del corredor.
// - fecha_nacimiento: Fecha de nacimiento.
// - sexo: Sexo del corredor (H o M).
// - limite: Máxima cantidad que se puede pagar.
// - pagado: Cantidad pagada por inscripciones.
/***************************************************************************/
Socio::Socio(int id_socio, string dni, string nombre, string apellidos,
             Fecha fecha_nacimiento, char sexo, double limite, double pagado)
    : id_socio(id_socio), dni(dni), nombre(nombre), apellidos(apellidos),
      fecha_nacimiento(fecha_nacimiento), sexo(sexo), limite(limite),
      pagado(pagado) {}

/***************************************************************************
// CONSTRUCTOR QUE RECIBE UNA LÍNEA DE TEXTO
// Inicializa un objeto Socio a partir de una línea de texto.
// Parámetros:
//      linea: string que contiene los datos del socio, separados
//             por un delimitador.
//      delimitador: char que separa los campos en la línea.
//
// Este constructor utiliza un bucle para extraer los diferentes campos
// de información del socio de la línea de texto. 
// 
// 1. Se utiliza `find(delimitador)` para localizar la posición
//    del delimitador en la línea. Esto permite saber dónde termina
//    el campo actual.
// 
// 2. Se utiliza `substr(0, pos)` para obtener la subcadena que representa
//    el campo actual, desde el inicio de la línea hasta la posición
//    del delimitador.
// 
// 3. Después de extraer el campo, se utiliza `erase(0, pos + 1)` para eliminar
//    el campo extraído y el delimitador de la línea, de modo que la línea
//    se reduzca y se prepare para extraer el siguiente campo.
// 
// 4. Este proceso se repite para cada campo hasta que todos los datos del socio
//    han sido extraídos y almacenados en los datos correspondientes.
***************************************************************************/
Socio::Socio(string linea, char delimitador) {
    size_t pos = 0;

    // EXTRAER id_socio
    pos = linea.find(delimitador);
    id_socio = stoi(EliminaEspaciosExtremos(linea.substr(0, pos)));
    linea.erase(0, pos + 1);

    // EXTRAER dni
    pos = linea.find(delimitador);
    dni = EliminaEspaciosExtremos(linea.substr(0, pos));
    linea.erase(0, pos + 1);

    // EXTRAER nombre
    pos = linea.find(delimitador);
    nombre = EliminaEspaciosExtremos(linea.substr(0, pos));
    linea.erase(0, pos + 1);

    // EXTRAER apellidos
    pos = linea.find(delimitador);
    apellidos = EliminaEspaciosExtremos(linea.substr(0, pos));
    linea.erase(0, pos + 1);

    // EXTRAER fecha_nacimiento
    pos = linea.find(delimitador);
    fecha_nacimiento = Fecha(EliminaEspaciosExtremos(linea.substr(0, pos))); 
    linea.erase(0, pos + 1);

    // EXTRAER sexo
    sexo = EliminaEspaciosExtremos(linea.substr(0, 2))[0];
    linea.erase(0, 2);

    // EXTRAER limite
    pos = linea.find(delimitador);
    limite = stod(EliminaEspaciosExtremos(linea.substr(0, pos)));
    linea.erase(0, pos + 1);

    // EXTRAER pagado
    pagado = stod(EliminaEspaciosExtremos(linea));
}

// CONVIERTE EL OBJETO A UNA CADENA
// Devuelve:
//      Un string que representa todos los campos del socio.
string Socio::ToString() const
{
    string sexo_str = (sexo == 'H') ? "HOMBRE" : "MUJER";
    return "[ " +
           FormatInt(id_socio, 2) + " | " + 
           FormatString(apellidos + ", " + nombre, 30) + " | " + 
           FormatString(dni, 9) + " | " + 
           FormatString(fecha_nacimiento.ToString(true), 9) + " | " + 
           FormatString(sexo_str, 6) + " | " + 
           FormatDouble(limite, 5, 2) + " € | " + 
           FormatDouble(pagado, 6, 2) + " €" + " ]" + "\n";
}

// MÉTODOS GET Y SET

int Socio::GetIdSocio() const {
    return id_socio;
}

// Establece el ID del socio.
// Parámetros:
//      nuevo_id: Nuevo ID a asignar al socio.
void Socio::SetIdSocio(int nuevo_id) {
    id_socio = nuevo_id;
}

string Socio::GetDni() const {
    return dni;
}

// Establece el DNI del socio.
// Parámetros:
//      nuevo_dni: String que contiene un nuevo DNI a asignar al socio.
void Socio::SetDni(string nuevo_dni) {
    dni = nuevo_dni;
}

string Socio::GetNombre() const {
    return nombre;
}

// Establece el nombre del socio.
// Parámetros:
//      nuevo_nombre:String que contiene un nuevo nombre a asignar al socio.
void Socio::SetNombre(string nuevo_nombre) {
    nombre = nuevo_nombre;
}

string Socio::GetApellidos() const {
    return apellidos;
}

// Establece los apellidos del socio.
// Parámetros:
//      nuevos_apellidos: String que contiene nuevos apellidos
//                        a asignar al socio.
void Socio::SetApellidos(string nuevos_apellidos) {
    apellidos = nuevos_apellidos;
}

Fecha Socio::GetFechaNacimiento() const {
    return fecha_nacimiento;
}

// Establece la fecha de nacimiento del socio.
// Parámetros:
//      nueva_fecha: String que contiene una
//                   nueva fecha de nacimiento a asignar al socio.
void Socio::SetFechaNacimiento(Fecha nueva_fecha) {
    fecha_nacimiento = nueva_fecha;
}

char Socio::GetSexo() const {
    return sexo;
}

// Establece el sexo del socio.
// Parámetros:
//      nuevo_sexo: Char (H/M) que contiene el sexo a asignar al socio.
// PRE: El nuevo char será H o M, no se contempla ninguna otra situación
void Socio::SetSexo(char nuevo_sexo) {
    sexo = nuevo_sexo;
}

double Socio::GetLimite() const {
    return limite;
}

// Establece el límite de pago del socio.
// Parámetros:
//      nuevo_limite: Double que representa un nuevo límite a asignar al socio.
void Socio::SetLimite(double nuevo_limite) {
    limite = nuevo_limite;
}

double Socio::GetPagado() const {
    return pagado;
}

// Establece la cantidad pagada por el socio.
// Parámetros:
//      nueva_cantidad: Double que representa una nueva
//                      cantidad pagada a asignar al socio.
void Socio::SetPagado(double nueva_cantidad) {
    pagado = nueva_cantidad;
}

/***************************************************************************/
// OPERADORES LÓGICOS
/***************************************************************************/

// Compara si dos objetos Socio son iguales por su IdSocio.
// Parámetros:
//      otro: Otro objeto Socio para comparar.
// Devuelve:
//      true si los IdSocio son idénticos, false en caso contrario.
bool Socio::operator==(const Socio& otro) const
{
    return (id_socio == otro.id_socio);
}

// Compara si dos objetos Socio son diferentes por su IdSocio.
// Parámetros:
//      otro: Otro objeto Socio para comparar.
// Devuelve:
//      true si los IdSocio son diferentes, false en caso contrario.
bool Socio::operator!=(const Socio& otro) const
{
    return !(*this == otro);
}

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
istream& operator>>(istream& flujo, Socio& socio)
{
    string linea;
    if (getline(flujo, linea)) {
        size_t pos = 0;
        char delimitador = '*';
        
        // EXTRAER id_socio
        pos = linea.find(delimitador);
        socio.id_socio = stoi(EliminaEspaciosExtremos
                        (linea.substr(0, pos)));
        linea.erase(0, pos + 1);
        
        // EXTRAER dni
        pos = linea.find(delimitador);
        socio.dni = EliminaEspaciosExtremos(linea.substr(0, pos));
        linea.erase(0, pos + 1);
        
        // EXTRAER nombre
        pos = linea.find(delimitador);
        socio.nombre = EliminaEspaciosExtremos(linea.substr(0, pos));
        linea.erase(0, pos + 1);
        
        // EXTRAER apellidos
        pos = linea.find(delimitador);
        socio.apellidos = EliminaEspaciosExtremos(linea.substr(0, pos));
        linea.erase(0, pos + 1);
        
        // EXTRAER fecha_nacimiento
        pos = linea.find(delimitador);
        socio.fecha_nacimiento = Fecha(EliminaEspaciosExtremos
                                      (linea.substr(0, pos))); 
        linea.erase(0, pos + 1);
        
        // EXTRAER sexo
        socio.sexo = EliminaEspaciosExtremos(linea.substr(0, 2))[0];
        linea.erase(0, 2);
        
        // EXTRAER limite
        pos = linea.find(delimitador);
        socio.limite = stod(EliminaEspaciosExtremos(linea.substr(0, pos)));
        linea.erase(0, pos + 1);
        
        // EXTRAER pagado
        socio.pagado = stod(EliminaEspaciosExtremos(linea));
    }
    return flujo;
}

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
ostream& operator<<(ostream& flujo, const Socio& socio)
{
    flujo << socio.id_socio << "*"
          << socio.dni << "*"
          << socio.nombre << "*"
          << socio.apellidos << "*"
          << socio.fecha_nacimiento << "*"
          << socio.sexo << "*"
          << socio.limite << "*"
          << socio.pagado;

    return flujo;
}














