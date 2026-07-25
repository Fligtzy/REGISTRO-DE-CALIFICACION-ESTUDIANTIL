# REGISTRO-DE-CALIFICACION-ESTUDIANTIL
# Registro de Calificaciones Estudiantiles

## Descripción del caso

Programa en C++ que permite registrar las calificaciones finales de los estudiantes de la asignatura de Cálculo Diferencial. El sistema captura por teclado el nombre y la nota de cada estudiante, muestra la lista completa en formato de tabla, identifica al estudiante con la nota más alta y al de la nota más baja, calcula el promedio general del grupo, e indica cuántos estudiantes aprobaron y cuántos reprobaron (nota mínima de aprobación: 70 puntos).

## Integrantes del grupo

| Nombre completo | Matrícula |
|---|---|
| Keury López | 2025-1868 |
| Pedro Edubique | 2025-1422 |
| Fausto Moreno  | 2025-1582 |

## Instrucciones de compilación y ejecución

1. Clonar el repositorio:
   ```bash
   git clone https://github.com/[usuario]/calificaciones-estudiantes-[nombre-del-grupo].git
   cd calificaciones-estudiantes-[nombre-del-grupo]
   ```

2. Compilar el programa con g++:
   ```bash
   g++ -o calificaciones calificaciones.cpp
   ```

3. Ejecutar el programa:
   ```bash
   ./calificaciones
   ```
   En Windows (con MinGW):
   ```bash
   calificaciones.exe
   ```

4. Seguir las instrucciones en pantalla: primero se ingresa la cantidad de estudiantes, luego el nombre y la calificación (0-100) de cada uno.

## Arreglos utilizados y paralelismo de índices

El programa utiliza dos arreglos unidimensionales:

- `string nombres[]`: almacena el nombre de cada estudiante.
- `float notas[]`: almacena la calificación correspondiente a cada estudiante.

Ambos arreglos están **sincronizados por índice**: la posición `i` de `nombres[]` siempre corresponde a la posición `i` de `notas[]`. Por ejemplo, `nombres[2]` y `notas[2]` pertenecen al mismo estudiante. Esto es lo que se conoce como **arreglos paralelos**: en lugar de crear una estructura combinada, se usan dos arreglos separados que se recorren juntos (con el mismo índice `i` en el ciclo `for`) para relacionar cada nombre con su nota.

Este enfoque permite, por ejemplo, que al buscar la nota más alta en `notas[]`, se pueda obtener directamente el nombre del estudiante correspondiente accediendo a `nombres[]` con ese mismo índice.

## Funciones del programa

| Función | Descripción |
|---|---|
| `leerNotaValida()` | Pide una nota por teclado y valida que esté entre 0 y 100 |
| `llenarDatos()` | Llena los arreglos de nombres y notas con datos ingresados por teclado |
| `mostrarDatos()` | Muestra la lista completa de estudiantes y notas en formato de tabla |
| `calcularPromedio()` | Calcula el promedio general de las notas |
| `buscarMaximo()` | Encuentra el estudiante con la nota más alta |
| `buscarMinimo()` | Encuentra el estudiante con la nota más baja |
| `contarAprobadosReprobados()` | Cuenta cuántos estudiantes aprobaron y cuántos reprobaron |

## Capturas de pantalla

Entrada de datos 1

<img width="959" height="473" alt="image" src="https://github.com/user-attachments/assets/dd2d5d0d-a443-4864-9764-157aea4bcea4" />

Entrada de datos 2

<img width="309" height="164" alt="image-1" src="https://github.com/user-attachments/assets/cf758b95-74a8-4ade-b476-4d822e9ccad7" />


Resultados 

<img width="953" height="395" alt="image-3" src="https://github.com/user-attachments/assets/6e960685-d172-4c1c-8030-a948f0ef73ac" />




