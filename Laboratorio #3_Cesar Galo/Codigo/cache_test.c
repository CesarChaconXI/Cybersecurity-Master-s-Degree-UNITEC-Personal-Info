#El codigo fue creado para la ejecucion del mismo en Kali Linux y se encarga de medir el tiempo de acceso a la memoria en dos casos:
1. Acceso secuencial: Donde se accede a los elementos del array en orden.
2. Acceso aleatorio: Donde se accede a los elementos del array en un orden aleatorio utilizando un array en indices. 

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000000

int main() {
    int *array = malloc(SIZE * sizeof(int));
    int *indices = malloc(SIZE * sizeof(int));

    if (array == NULL || indices == NULL) {
        printf("Error al reservar memoria\n");
        return 1;
    }

    for (int i = 0; i < SIZE; i++) {
        array[i] = 0;
        indices[i] = i;
    }

    for (int i = SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }

    clock_t inicio, fin;
    double tiempo_secuencial, tiempo_aleatorio;

    inicio = clock();
    for (int i = 0; i < SIZE; i++) {
        array[i]++;
    }
    fin = clock();
    tiempo_secuencial = (double)(fin - inicio) / CLOCKS_PER_SEC;

    inicio = clock();
    for (int i = 0; i < SIZE; i++) {
        array[indices[i]]++;
    }
    fin = clock();
    tiempo_aleatorio = (double)(fin - inicio) / CLOCKS_PER_SEC;

    printf("Tiempo de acceso secuencial: %f segundos\n", tiempo_secuencial);
    printf("Tiempo de acceso aleatorio: %f segundos\n", tiempo_aleatorio);

    free(array);
    free(indices);

    return 0;
}