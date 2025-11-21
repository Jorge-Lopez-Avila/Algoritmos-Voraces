#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Estructura para cada item */
typedef struct {
    int id;
    double valor;
    double peso;
    double ratio;  // valor/peso
} Item;

/* Comparador para ordenar por ratio (descendente) */
int compararItems(const void *a, const void *b) {
    double r1 = ((const Item *)a)->ratio;
    double r2 = ((const Item *)b)->ratio;
    
    if (r1 < r2) return 1;   // b va primero
    if (r1 > r2) return -1;  // a va primero
    return 0;                 // iguales
}

double mochila_fraccionaria(double capacidad, Item items[], int n) {
    int i;
    double capacidad_restante = capacidad;
    double valor_total = 0.0;
    
    // Calcular ratios
    for (i = 0; i < n; i++) {
        items[i].ratio = items[i].valor / items[i].peso;
    }
    
    // Ordenar por ratio (descendente)
    qsort(items, n, sizeof(Item), compararItems);
    
    printf("\nCapacidad de la mochila: %.2f kg\n", capacidad);
    printf("\nItems disponibles (ordenados por valor/peso):\n");
    printf("%-15s %8s %8s %10s\n", "Nombre", "Valor", "Peso", "Ratio");
    printf("--------------------------------------------------\n");
    
    for (i = 0; i < n; i++) {
        printf("Item %-10d $%7.2f %7.2f kg %9.2f\n", 
               items[i].id, items[i].valor, items[i].peso, items[i].ratio);
    }
    
    printf("SELECCION DE ITEMS:\n");
    // Seleccionar items
    for (i = 0; i < n; i++) {
        if (capacidad_restante >= items[i].peso) {
            // Tomar el item completo
            printf("Item %-10d - 100%% (%.2f kg) - Valor: $%.2f\n",
                   items[i].id, items[i].peso, items[i].valor);
            valor_total += items[i].valor;
            capacidad_restante -= items[i].peso;
        } else if (capacidad_restante > 0) {
            // Tomar fracción del item
            double fraccion = capacidad_restante / items[i].peso;
            double valor_fraccion = items[i].valor * fraccion;
            printf("Item %-10d - %.1f%% (%.2f kg) - Valor: $%.2f\n",
                   items[i].id, fraccion * 100, capacidad_restante, valor_fraccion);
            valor_total += valor_fraccion;
            capacidad_restante = 0;
            break;
        }
        
        if (capacidad_restante == 0) {
            break;
        }
    }
    
    printf("--------------------------------------------------\n");
    printf("Valor total obtenido: $%.2f\n", valor_total);
    printf("Capacidad utilizada: %.2f kg\n\n", capacidad - capacidad_restante);
    
    return valor_total;
}

/* Función para generar items aleatorios */
void generar_items_aleatorios(Item items[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        items[i].id = i + 1;
        items[i].valor = 50 + rand() % 451;  // Valor entre 50 y 500
        items[i].peso = 5 + rand() % 46;     // Peso entre 5 y 50
    }
}

int main(void) {
    int opcion;
    int num_items;
    double capacidad;
    char continuar;
    
    printf("PROBLEMA DE LA MOCHILA FRACCIONARIA\n");

    // Inicializar generador de números aleatorios
    srand((unsigned int)time(NULL));
    
    do {
        printf("\n¿Con cuantos articulos desea probar?\n");
        printf("1. 10 articulos\n");
        printf("2. 100 articulos\n");
        printf("3. 1000 articulos\n");
        printf("4. Cantidad personalizada\n");
        printf("0. Salir\n");
        printf("\nSeleccione una opcion: ");
        
        if (scanf("%d", &opcion) != 1) {
            printf("Error: Por favor ingrese un numero valido.\n");
            while (getchar() != '\n');
            continue;
        }
        
        if (opcion == 0) {
            printf("\n¡Gracias por usar el programa!\n");
            break;
        }
        
        // Determinar número de items
        switch (opcion) {
            case 1:
                num_items = 10;
                break;
            case 2:
                num_items = 100;
                break;
            case 3:
                num_items = 1000;
                break;
            case 4:
                printf("Ingrese el numero de articulos: ");
                if (scanf("%d", &num_items) != 1 || num_items <= 0) {
                    printf("Error: Numero invalido.\n");
                    continue;
                }
                break;
            default:
                printf("Opcion no valida. Intente de nuevo.\n");
                continue;
        }
        
        // Solicitar capacidad
        printf("Ingrese la capacidad de la mochila (kg): ");
        if (scanf("%lf", &capacidad) != 1 || capacidad <= 0) {
            printf("Error: La capacidad debe ser positiva.\n");
            continue;
        }
        
        printf("PRUEBA CON %d ARTICULOS\n", num_items);
        
        // Reservar memoria para items
        Item *items = (Item *)malloc(num_items * sizeof(Item));
        if (items == NULL) {
            printf("Error: No se pudo reservar memoria.\n");
            return 1;
        }
        
        generar_items_aleatorios(items, num_items);

        mochila_fraccionaria(capacidad, items, num_items);

        free(items);

        printf("¿Desea probar con otra cantidad? (s/n): ");
        scanf(" %c", &continuar);
        
        if (continuar != 's' && continuar != 'S') {
            printf("\n¡Gracias por usar el programa!\n");
            break;
        }
        
    } while (1);
    
    return 0;
}