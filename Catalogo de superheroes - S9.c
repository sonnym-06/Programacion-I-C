/* UNIVERSIDAD DE LAS AMERICAS
TAREA NUMERO 9
ESTRUCTURAS DE SUPERHEROES
INTEGRANTES:    MARTINA PORRAS
                KEIRA ANAGUANO
                CHRISTOPHER ALVIA
FECHA: 25/05/2026   */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEROES 10

// Estructura anidada: Ficha Técnica
typedef struct {
    char ciudadOrigen[50];
    char poderes[100];
    char debilidades[100];
    char archienemigo[80];
    char saga[20]; // "Marvel", "DC Comic" u "Otro"
} FichaTecnica;

// Estructura principal: Superhéroe
typedef struct {
    int id;
    char nombre[80];
    float peso;
    float altura;
    FichaTecnica ficha;
    char estado[3]; // "SI" (Vigente) o "NO"
} Superheroe;

// --- Prototipos de funciones modulares ---
void limpiarBuffer();
void leerCadena(char *destino, int longitud);
void registrarHeroe(Superheroe *catalogo, int *cantidad);
void mostrarTabla(Superheroe *catalogo, int cantidad);
void buscarHeroe(Superheroe *catalogo, int cantidad);
void actualizarEstado(Superheroe *catalogo, int *cantidad);
void eliminarHeroe(Superheroe *catalogo, int *cantidad);
int verificarArchienemigoLibre(Superheroe *catalogo, int cantidad, char *enemigo, int idIgnorado);

// --- Función principal ---
// Propósito: Punto de entrada del programa. Gestiona el menú principal.
int main() {
    // Variables de datos: Almacenan la base de datos y la cantidad actual
    Superheroe catalogo[MAX_HEROES];
    int cantidadHeroes = 0; 
    
    // Variable de control: Dirige el flujo del menú
    int opcion;

    // Ciclo do-while: Mantiene el programa en ejecución hasta que el usuario elija salir (opción 6).
    do {
        printf("\n=== GESTOR DE CATALOGO DE SUPERHEROES ===\n");
        printf("1. Registrar Superheroe\n");
        printf("2. Mostrar Tabla Completa\n");
        printf("3. Buscar Superheroe\n");
        printf("4. Actualizar Estado (y revisar Archienemigos)\n");
        printf("5. Eliminar Superheroe\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        
        scanf("%d", &opcion);
        // Limpieza de buffer estrictamente DESPUÉS de la entrada para evitar lecturas fantasma
        limpiarBuffer(); 

        switch(opcion) {
            case 1: registrarHeroe(catalogo, &cantidadHeroes); break;
            case 2: mostrarTabla(catalogo, cantidadHeroes); break;
            case 3: buscarHeroe(catalogo, cantidadHeroes); break;
            case 4: actualizarEstado(catalogo, &cantidadHeroes); break;
            case 5: eliminarHeroe(catalogo, &cantidadHeroes); break;
            case 6: printf("Saliendo del programa...\n"); break;
            default: printf("Opcion invalida. Intente de nuevo.\n");
        }
    } while(opcion != 6);

    return 0;
}

// --- Implementación de Funciones ---

// Función: limpiarBuffer
// Propósito: Consume todos los caracteres residuales en la entrada estándar (stdin) hasta encontrar un salto de línea.
void limpiarBuffer() {
    // Variable de control temporal: Almacena el carácter leído
    int c;
    // Ciclo while: Lee y descarta caracteres uno por uno hasta que se topa con '\n' o el fin de archivo (EOF).
    while ((c = getchar()) != '\n' && c != EOF);
}

// Función: leerCadena
// Propósito: Lee una cadena de texto permitiendo espacios y elimina el salto de línea automático que genera fgets.
void leerCadena(char *destino, int longitud) {
    fgets(destino, longitud, stdin);
    destino[strcspn(destino, "\n")] = 0; // Sustituye el '\n' por el carácter nulo '\0'
}

// Función: registrarHeroe
// Propósito: Añade un nuevo superhéroe al arreglo validando que no se exceda el límite y que el ID no se repita.
void registrarHeroe(Superheroe *catalogo, int *cantidad) {
    if (*cantidad >= MAX_HEROES) {
        printf("\n[ERROR] Capacidad maxima de 10 miembros alcanzada.\n");
        return;
    }

    // Variable de datos: Estructura temporal para construir el nuevo registro
    Superheroe nuevo;
    // Variable de control (bandera): Determina si el ciclo de validación debe detenerse
    int idValido;

    printf("\n--- REGISTRAR NUEVO SUPERHEROE ---\n");
    
    // Ciclo do-while: Fuerza al usuario a introducir un ID hasta que este no exista en el catálogo.
    do {
        idValido = 1; // Asumimos que es válido inicialmente
        printf("ID (entero unico): ");
        scanf("%d", &nuevo.id);
        limpiarBuffer(); 

        // Variable de control del for: 'i' itera sobre los héroes registrados
        // Ciclo for: Recorre el catálogo existente para comparar IDs.
        for (int i = 0; i < *cantidad; i++) {
            if (catalogo[i].id == nuevo.id) {
                printf("[ERROR] El ID ya existe. Intente con otro.\n");
                idValido = 0; // Si hay coincidencia, cambia la bandera a inválido
                break; // Rompe el ciclo for temprano por eficiencia
            }
        }
    } while (!idValido); // Se repite si idValido es 0

    // Carga de datos de la estructura
    printf("Nombre: ");
    leerCadena(nuevo.nombre, 80);

    printf("Peso (kg): ");
    scanf("%f", &nuevo.peso);
    limpiarBuffer();

    printf("Altura (m): ");
    scanf("%f", &nuevo.altura);
    limpiarBuffer();

    printf("Ciudad de Origen: ");
    leerCadena(nuevo.ficha.ciudadOrigen, 50);

    printf("Poderes: ");
    leerCadena(nuevo.ficha.poderes, 100);

    printf("Debilidades: ");
    leerCadena(nuevo.ficha.debilidades, 100);

    printf("Archienemigo: ");
    leerCadena(nuevo.ficha.archienemigo, 80);

    printf("Saga (Marvel / DC Comic / Otro): ");
    leerCadena(nuevo.ficha.saga, 20);

    strcpy(nuevo.estado, "SI"); // Estado por defecto

    // Asignación mediante desreferenciación del puntero cantidad
    catalogo[*cantidad] = nuevo;
    (*cantidad)++;
    printf("\n[EXITO] Superheroe registrado correctamente.\n");
}

// Función: mostrarTabla
// Propósito: Imprime todos los registros actuales en un formato de columnas ordenado.
void mostrarTabla(Superheroe *catalogo, int cantidad) {
    if (cantidad == 0) {
        printf("\nEl catalogo esta vacio.\n");
        return;
    }
    printf("\n%-5s | %-20s | %-6s | %-6s | %-15s | %-15s | %-6s\n", 
           "ID", "Nombre", "Peso", "Altura", "Archienemigo", "Saga", "Estado");
    printf("----------------------------------------------------------------------------------------\n");
    
    // Variable de control: 'i'
    // Ciclo for: Recorre secuencialmente todos los registros para imprimirlos.
    for (int i = 0; i < cantidad; i++) {
        printf("%-5d | %-20s | %-6.2f | %-6.2f | %-15s | %-15s | %-6s\n",
               catalogo[i].id, catalogo[i].nombre, catalogo[i].peso, 
               catalogo[i].altura, catalogo[i].ficha.archienemigo, 
               catalogo[i].ficha.saga, catalogo[i].estado);
    }
}

// Función: buscarHeroe
// Propósito: Localiza un registro específico preguntando al usuario si desea buscar por ID o por Nombre exacto.
void buscarHeroe(Superheroe *catalogo, int cantidad) {
    // Variables de control: opcion (decide la ruta if/else), encontrado (bandera de éxito)
    int opcion, encontrado = 0;
    // Variables de datos: Almacenan la entrada del usuario para la búsqueda
    int idBusqueda;
    char nombreBusqueda[80];

    printf("\nBuscar por:\n1. ID\n2. Nombre\nOpcion: ");
    scanf("%d", &opcion);
    limpiarBuffer();

    if (opcion == 1) {
        printf("Ingrese el ID: ");
        scanf("%d", &idBusqueda);
        limpiarBuffer();
    } else {
        printf("Ingrese el Nombre: ");
        leerCadena(nombreBusqueda, 80);
    }

    // Variable de control: 'i'
    // Ciclo for: Recorre el catálogo evaluando si se cumple el criterio de búsqueda en cada iteración.
    for (int i = 0; i < cantidad; i++) {
        if ((opcion == 1 && catalogo[i].id == idBusqueda) || 
            (opcion == 2 && strcmp(catalogo[i].nombre, nombreBusqueda) == 0)) {
            
            printf("\n--- DATOS DEL SUPERHEROE ---\n");
            printf("ID: %d\nNombre: %s\n", catalogo[i].id, catalogo[i].nombre);
            printf("Peso: %.2f kg\nAltura: %.2f m\n", catalogo[i].peso, catalogo[i].altura);
            printf("Ciudad: %s\n", catalogo[i].ficha.ciudadOrigen);
            printf("Poderes: %s\n", catalogo[i].ficha.poderes);
            printf("Debilidades: %s\n", catalogo[i].ficha.debilidades);
            printf("Archienemigo: %s\n", catalogo[i].ficha.archienemigo);
            printf("Saga: %s\nEstado Vigente: %s\n", catalogo[i].ficha.saga, catalogo[i].estado);
            
            encontrado = 1; // Cambia la bandera para evitar el mensaje de "no encontrado"
            break; // Termina la búsqueda una vez hallado el registro
        }
    }
    if (!encontrado) printf("\n[AVISO] Superheroe no encontrado.\n");
}

// Función: verificarArchienemigoLibre
// Propósito: Comprueba si un villano específico ya no tiene un contrincante activo (estado "SI") en la ciudad.
int verificarArchienemigoLibre(Superheroe *catalogo, int cantidad, char *enemigo, int idIgnorado) {
    // Variable de control: 'i'
    // Ciclo for: Revisa todos los héroes registrados, omitiendo al héroe que acabamos de desactivar.
    for (int i = 0; i < cantidad; i++) {
        if (catalogo[i].id != idIgnorado && strcmp(catalogo[i].estado, "SI") == 0) {
            if (strcmp(catalogo[i].ficha.archienemigo, enemigo) == 0) {
                return 0; // Falso: Hay otro héroe activo luchando contra este enemigo
            }
        }
    }
    return 1; // Verdadero: El enemigo quedó libre sin héroes activos
}

// Función: actualizarEstado
// Propósito: Alterna el estado de "SI" a "NO" (o viceversa) de un héroe y dispara la alerta de archienemigo libre si aplica.
void actualizarEstado(Superheroe *catalogo, int *cantidad) {
    // Variable de control: encontrado (bandera)
    int encontrado = 0;
    // Variable de datos: idBusqueda
    int idBusqueda;
    
    printf("\nIngrese el ID del Superheroe a actualizar: ");
    scanf("%d", &idBusqueda);
    limpiarBuffer();

    // Variable de control: 'i'
    // Ciclo for: Busca secuencialmente el ID proporcionado.
    for (int i = 0; i < *cantidad; i++) {
        if (catalogo[i].id == idBusqueda) {
            encontrado = 1;
            
            // Alternancia lógica de cadenas
            if (strcmp(catalogo[i].estado, "SI") == 0) {
                strcpy(catalogo[i].estado, "NO");
                printf("\n[EXITO] El estado de %s cambio a NO.\n", catalogo[i].nombre);
                
                // Lógica de valor agregado: Se revisa el estatus del archienemigo
                if (verificarArchienemigoLibre(catalogo, *cantidad, catalogo[i].ficha.archienemigo, catalogo[i].id)) {
                    printf("\n[ALERTA] El archienemigo '%s' se ha quedado sin oposicion en la ciudad.", catalogo[i].ficha.archienemigo);
                    printf("\n¿Deseas registrar un nuevo heroe ahora mismo para combatirlo? (S/N): ");
                    
                    // Variable de datos temporal para la decisión
                    char respuesta;
                    scanf("%c", &respuesta);
                    limpiarBuffer();
                    
                    if (respuesta == 'S' || respuesta == 's') {
                        registrarHeroe(catalogo, cantidad); // Llamada modular
                    }
                }
            } else {
                strcpy(catalogo[i].estado, "SI");
                printf("\n[EXITO] El estado de %s cambio a SI.\n", catalogo[i].nombre);
            }
            break;
        }
    }
    if (!encontrado) printf("\n[AVISO] Superheroe no encontrado.\n");
}

// Función: eliminarHeroe
// Propósito: Borra un registro basándose en su ID "aplastando" los datos con los elementos que le siguen en el arreglo.
void eliminarHeroe(Superheroe *catalogo, int *cantidad) {
    // Variable de control: encontrado (bandera)
    int encontrado = 0;
    // Variable de datos: idBusqueda
    int idBusqueda;

    printf("\nIngrese el ID del Superheroe a eliminar: ");
    scanf("%d", &idBusqueda);
    limpiarBuffer();

    // Variable de control del ciclo exterior: 'i' localiza la posición del elemento a eliminar.
    // Ciclo for exterior: Búsqueda lineal del elemento.
    for (int i = 0; i < *cantidad; i++) {
        if (catalogo[i].id == idBusqueda) {
            encontrado = 1;
            
            // Variable de control del ciclo interior: 'j' maneja el índice de desplazamiento.
            // Ciclo for interior: Desplaza todos los elementos posteriores una posición hacia atrás, sobrescribiendo el dato eliminado.
            for (int j = i; j < (*cantidad) - 1; j++) {
                catalogo[j] = catalogo[j + 1];
            }
            (*cantidad)--; // Disminuye el total de registros lógicos en el sistema
            printf("\n[EXITO] Registro eliminado correctamente.\n");
            break;
        }
    }
    if (!encontrado) printf("\n[AVISO] Superheroe no encontrado.\n");
}