#include <stdio.h>
#include <stdlib.h>

/* Estructura para almacenar el resultado de cada denominación */
typedef struct {
    int denominacion;
    int cantidad;
} ResultadoMoneda;

int cambio_monedas(int cantidad, int monedas[], int num_monedas, ResultadoMoneda resultado[]) {
    int i, j;
    int total_monedas = 0;
    int resultado_count = 0;
    
    // Ordenar monedas de mayor a menor (Bubble Sort simple)
    for (i = 0; i < num_monedas - 1; i++) {
        for (j = 0; j < num_monedas - i - 1; j++) {
            if (monedas[j] < monedas[j + 1]) {
                int temp = monedas[j];
                monedas[j] = monedas[j + 1];
                monedas[j + 1] = temp;
            }
        }
    }
    
    printf("\nCambio para: %d unidades\n", cantidad);
    printf("Monedas disponibles: ");
    for (i = 0; i < num_monedas; i++) {
        printf("%d ", monedas[i]);
    }
    printf("\n");
    printf("----------------------------------------\n");
    
    // Aplicar algoritmo voraz
    for (i = 0; i < num_monedas; i++) {
        if (cantidad >= monedas[i]) {
            int num_monedas_usadas = cantidad / monedas[i];
            cantidad = cantidad % monedas[i];
            
            // Guardar en el resultado
            resultado[resultado_count].denominacion = monedas[i];
            resultado[resultado_count].cantidad = num_monedas_usadas;
            resultado_count++;
            
            total_monedas += num_monedas_usadas;
            printf("Moneda de %d: %d moneda(s)\n", monedas[i], num_monedas_usadas);
        }
    }
    
    printf("----------------------------------------\n");
    printf("Total de monedas usadas: %d\n\n", total_monedas);
    
    return total_monedas;
}

int main(void) {
    int opcion;
    int cantidad;
    int monedas[] = {1, 5, 10, 25};  // Denominaciones disponibles
    int num_monedas = 4;
    ResultadoMoneda resultado[10];  // Array para almacenar resultados
    char continuar;
    

    printf("PROBLEMA DEL CAMBIO DE MONEDAS\n");

    do {
        printf("\nIngrese la cantidad N para hacer el cambio (0 para salir): ");
        
        if (scanf("%d", &cantidad) != 1) {
            printf("Error: Por favor ingrese un numero valido.\n");
            // Limpiar buffer de entrada
            while (getchar() != '\n');
            continue;
        }
        
        if (cantidad == 0) {
            printf("\n¡Gracias por usar el programa!\n");
            break;
        }
        
        if (cantidad < 0) {
            printf("Error: Ingrese un numero positivo.\n");
            continue;
        }
        
        // Llamar a la función de cambio
        cambio_monedas(cantidad, monedas, num_monedas, resultado);
        
        // Preguntar si desea continuar
        printf("¿Desea probar con otro valor? (s/n): ");
        scanf(" %c", &continuar);  // Espacio antes de %c para ignorar whitespace
        
        if (continuar != 's' && continuar != 'S') {
            printf("\n¡Gracias por usar el programa!\n");
            break;
        }
        
    } while (1);
    
    return 0;
}