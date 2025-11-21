#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Estructura para cada actividad */
typedef struct {
    int id;      /* numero original de la actividad (1,2,3,...) */
    int inicio;
    int fin;
} Actividad;

/* Comparador para ordenar por tiempo de fin (ascendente) */
int compararActividades(const void *a, const void *b) {
    int f1 = ((const Actividad *)a)->fin;
    int f2 = ((const Actividad *)b)->fin;
    return f1 - f2;
}

int main(void) {
    int n, i;
    int opcionDatos;

    printf(" Seleccion de actividades \n");
    printf("Numero de actividades: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Numero de actividades invalido.\n");
        return 1;
    }

    Actividad *acts = (Actividad *)malloc(n * sizeof(Actividad));
    if (acts == NULL) {
        printf("No se pudo reservar memoria.\n");
        return 1;
    }

    printf("\n Ingresa los datos de manera:\n");
    printf("1) Captura manual\n");
    printf("2) Generar aleatoriamente\n");
    printf("Opcion: ");
    scanf("%d", &opcionDatos);

    if (opcionDatos == 1) {
        /* Captura manual */
        printf("\nIntroduce inicio y fin de cada actividad (ejemplo: 1 4):\n");
        for (i = 0; i < n; i++) {
            acts[i].id = i + 1;
            printf("Actividad %d (inicio fin): ", i + 1);
            scanf("%d %d", &acts[i].inicio, &acts[i].fin);
            if (acts[i].fin < acts[i].inicio) {
                printf("El tiempo de fin debe ser >= inicio.\n");
                free(acts);
                return 1;
            }
        }
    } else {
        /* Generación aleatoria de actividades */
        int maxTiempo = 20;      /* horizonte de tiempo */
        int maxDuracion = 6;     /* duración máxima */

        srand((unsigned int)time(NULL));
        printf("\nGenerando %d actividades aleatorias...\n", n);

        for (i = 0; i < n; i++) {
            int inicio = rand() % maxTiempo;
            int duracion = 1 + rand() % maxDuracion;  
            int fin = inicio + duracion;

            acts[i].id = i + 1;
            acts[i].inicio = inicio;
            acts[i].fin = fin;
        }

        printf("\nActividades generadas (id, inicio, fin):\n");
        for (i = 0; i < n; i++) {
            printf("Actividad %2d: inicio = %2d, fin = %2d\n",
                   acts[i].id, acts[i].inicio, acts[i].fin);
        }
    }

    /* Ordenar por tiempo de fin */
    qsort(acts, n, sizeof(Actividad), compararActividades);

    printf("\nConjunto de actividades seleccionadas (maximo numero sin traslape):\n");

    int count = 0;
    int ultimoFin = -1;   /* menor que cualquier tiempo de inicio valido */

    for (i = 0; i < n; i++) {
        if (acts[i].inicio >= ultimoFin) {
            /* Actividad compatible, se selecciona */
            printf("Actividad original #%d: inicio = %d, fin = %d\n",
                   acts[i].id, acts[i].inicio, acts[i].fin);
            ultimoFin = acts[i].fin;
            count++;
        }
    }

    printf("\nNumero total de actividades seleccionadas: %d\n", count);

    free(acts);
    return 0;
}
