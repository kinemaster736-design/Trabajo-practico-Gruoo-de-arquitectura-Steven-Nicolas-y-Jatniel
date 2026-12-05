#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_HILOS 4
#define ITERACIONES 1000000000L // 1,000 millones de términos para alta precisión

double sumas_parciales[NUM_HILOS];

void* calcular_leibniz(void* arg) {
    int id = *(int*)arg;
    long bloque = ITERACIONES / NUM_HILOS;
    long inicio = id * bloque;
    long fin = (id == NUM_HILOS - 1) ? ITERACIONES : inicio + bloque;

    double suma_local = 0.0;

    for (long k = inicio; k < fin; k++) {
        // Fórmula de Leibniz: (-1)^k / (2k + 1)
        double termino = 1.0 / (2.0 * k + 1.0);
        if (k % 2 == 0) {
            suma_local += termino;
        } else {
            suma_local -= termino;
        }
    }

    sumas_parciales[id] = suma_local;
    printf("[Hilo %d] Termino rango %ld a %ld | Suma parcial: %.10f\n", 
           id + 1, inicio, fin - 1, suma_local);
    return NULL;
}

int main() {
    pthread_t hilos[NUM_HILOS];
    int ids[NUM_HILOS];

    printf("Calculando PI con la Serie de Leibniz (%ld iteraciones, %d hilos)...\n\n", 
           ITERACIONES, NUM_HILOS);

    // Crear los 4 hilos
    for (int i = 0; i < NUM_HILOS; i++) {
        ids[i] = i;
        pthread_create(&hilos[i], NULL, calcular_leibniz, &ids[i]);
    }

    // Esperar a todos y sumar sus resultados parciales
    double suma_total = 0.0;
    for (int i = 0; i < NUM_HILOS; i++) {
        pthread_join(hilos[i], NULL);
        suma_total += sumas_parciales[i];
    }

    // Como arctan(1) = pi / 4, multiplicamos por 4
    double pi_aproximado = 4.0 * suma_total;

    printf("\nValor aproximado de PI: %.12f\n", pi_aproximado);
    printf("Valor real de referencia: 3.141592653590\n");

    return 0;
}
