/*
 * Actividad: Registro de calificaciones estudiantiles
 * Materia: Logica de Programacion
 * Prof. Gamalier Reyes del Carmen
 *
 * Descripcion:
 * Programa que utiliza dos arreglos paralelos (nombres y notas) para
 * almacenar la informacion de los estudiantes, mostrarla en tabla,
 * calcular el promedio general, encontrar la nota mas alta y mas baja,
 * y contar cuantos estudiantes aprobaron o reprobaron.
 *
 * Paralelismo de indices:
 * La posicion "i" del arreglo nombres[] corresponde siempre a la
 * posicion "i" del arreglo notas[]. Es decir, nombres[3] y notas[3]
 * pertenecen al mismo estudiante.
 */

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_ESTUDIANTES = 10;   // tamano maximo del arreglo
const float NOTA_MINIMA_APROBAR = 70.0; // nota minima para aprobar

// ---------------------------------------------------------
// Prototipos de funciones
// ---------------------------------------------------------
void llenarDatos(string nombres[], float notas[], int cantidad);
void mostrarDatos(const string nombres[], const float notas[], int cantidad);
float calcularPromedio(const float notas[], int cantidad);
void buscarMaximo(const string nombres[], const float notas[], int cantidad, string& nombreMax, float& notaMax);
void buscarMinimo(const string nombres[], const float notas[], int cantidad, string& nombreMin, float& notaMin);
void contarAprobadosReprobados(const float notas[], int cantidad, int& aprobados, int& reprobados);
float leerNotaValida();

// ---------------------------------------------------------
// Funcion principal
// ---------------------------------------------------------
int main() {
    string nombres[MAX_ESTUDIANTES];
    float notas[MAX_ESTUDIANTES];
    int cantidad;

    cout << "=== REGISTRO DE CALIFICACIONES ESTUDIANTILES ===" << endl;
    cout << "Ingrese la cantidad de estudiantes a registrar (maximo "
        << MAX_ESTUDIANTES << "): ";
    cin >> cantidad;

    // Validacion de la cantidad ingresada
    while (cantidad <= 0 || cantidad > MAX_ESTUDIANTES) {
        cout << "Cantidad invalida. Ingrese un numero entre 1 y "
            << MAX_ESTUDIANTES << ": ";
        cin >> cantidad;
    }

    // 1. Llenar los arreglos con los datos ingresados por teclado
    llenarDatos(nombres, notas, cantidad);

    // 2. Mostrar la tabla completa de estudiantes y notas
    mostrarDatos(nombres, notas, cantidad);

    // 3. Calcular y mostrar el promedio general
    float promedio = calcularPromedio(notas, cantidad);
    cout << fixed << setprecision(2);
    cout << "\nPromedio general del grupo: " << promedio << endl;

    // 4. Buscar y mostrar el estudiante con la nota mas alta
    string nombreMax;
    float notaMax;
    buscarMaximo(nombres, notas, cantidad, nombreMax, notaMax);
    cout << "Estudiante con la nota mas alta: " << nombreMax
        << " (" << notaMax << ")" << endl;

    // 5. Buscar y mostrar el estudiante con la nota mas baja
    string nombreMin;
    float notaMin;
    buscarMinimo(nombres, notas, cantidad, nombreMin, notaMin);
    cout << "Estudiante con la nota mas baja: " << nombreMin
        << " (" << notaMin << ")" << endl;

    // 6. Contar aprobados y reprobados
    int aprobados, reprobados;
    contarAprobadosReprobados(notas, cantidad, aprobados, reprobados);
    cout << "\nEstudiantes aprobados (nota >= " << NOTA_MINIMA_APROBAR
        << "): " << aprobados << endl;
    cout << "Estudiantes reprobados (nota < " << NOTA_MINIMA_APROBAR
        << "): " << reprobados << endl;

    return 0;
}

// ---------------------------------------------------------
// Funcion: leerNotaValida
// Pide una nota por teclado y valida que este en el rango 0-100.
// Se repite hasta que el usuario ingrese un valor valido.
// ---------------------------------------------------------
float leerNotaValida() {
    float nota;
    cin >> nota;

    while (cin.fail() || nota < 0 || nota > 100) {
        // Si el usuario ingreso algo que no es un numero, limpiamos el error
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Nota invalida. Debe estar entre 0 y 100. Intente de nuevo: ";
        cin >> nota;
    }
    return nota;
}

// ---------------------------------------------------------
// Funcion: llenarDatos
// Recorre el arreglo con un ciclo for pidiendo nombre y nota
// para cada estudiante, y valida la nota ingresada.
// ---------------------------------------------------------
void llenarDatos(string nombres[], float notas[], int cantidad) {
    // Limpiamos el buffer antes de leer nombres con getline
    cin.ignore();

    for (int i = 0; i < cantidad; i++) {
        cout << "\n--- Estudiante " << (i + 1) << " ---" << endl;

        cout << "Nombre: ";
        getline(cin, nombres[i]);

        cout << "Calificacion (0-100): ";
        notas[i] = leerNotaValida();

        // Limpiamos el salto de linea que queda despues de leer el float
        cin.ignore();
    }
}

// ---------------------------------------------------------
// Funcion: mostrarDatos
// Recorre ambos arreglos en paralelo (mismo indice) y muestra
// la informacion en formato de tabla usando setw para alinear.
// ---------------------------------------------------------
void mostrarDatos(const string nombres[], const float notas[], int cantidad) {
    cout << "\n=== LISTADO DE ESTUDIANTES ===" << endl;
    cout << left << setw(25) << "Nombre" << right << setw(10) << "Nota" << endl;
    cout << "----------------------------------" << endl;

    for (int i = 0; i < cantidad; i++) {
        cout << left << setw(25) << nombres[i]
            << right << setw(10) << fixed << setprecision(2) << notas[i]
            << endl;
    }
}

// ---------------------------------------------------------
// Funcion: calcularPromedio
// Suma todas las notas del arreglo con un ciclo for y divide
// entre la cantidad total de estudiantes.
// ---------------------------------------------------------
float calcularPromedio(const float notas[], int cantidad) {
    float suma = 0;

    for (int i = 0; i < cantidad; i++) {
        suma += notas[i];
    }

    return suma / cantidad;
}

// ---------------------------------------------------------
// Funcion: buscarMaximo
// Recorre el arreglo de notas comparando con if para encontrar
// el valor mas alto, y guarda el nombre correspondiente usando
// el mismo indice (paralelismo de arreglos).
// ---------------------------------------------------------
void buscarMaximo(const string nombres[], const float notas[], int cantidad, string& nombreMax, float& notaMax) {
    int indiceMax = 0; // asumimos que el primero es el mayor

    for (int i = 1; i < cantidad; i++) {
        if (notas[i] > notas[indiceMax]) {
            indiceMax = i;
        }
    }

    nombreMax = nombres[indiceMax];
    notaMax = notas[indiceMax];
}

// ---------------------------------------------------------
// Funcion: buscarMinimo
// Igual logica que buscarMaximo, pero comparando para encontrar
// el valor mas bajo.
// ---------------------------------------------------------
void buscarMinimo(const string nombres[], const float notas[], int cantidad, string& nombreMin, float& notaMin) {
    int indiceMin = 0; // asumimos que el primero es el menor

    for (int i = 1; i < cantidad; i++) {
        if (notas[i] < notas[indiceMin]) {
            indiceMin = i;
        }
    }

    nombreMin = nombres[indiceMin];
    notaMin = notas[indiceMin];
}

// ---------------------------------------------------------
// Funcion: contarAprobadosReprobados
// Recorre el arreglo de notas y clasifica cada una segun la
// nota minima de aprobacion definida como constante global.
// ---------------------------------------------------------
void contarAprobadosReprobados(const float notas[], int cantidad, int& aprobados, int& reprobados) {
    aprobados = 0;
    reprobados = 0;

    for (int i = 0; i < cantidad; i++) {
        if (notas[i] >= NOTA_MINIMA_APROBAR) {
            aprobados++;
        }
        else {
            reprobados++;
        }
    }
}