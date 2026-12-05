#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <time.h>

#define TOTAL_NUMEROS 10000000 // 10 millones
#define NUM_HILOS 4

int *arreglo;
long total_primos = 0; // Variable global compartida
pthread_mutex_t mutex_primos;

// Función optimizada para verificar si un número es primo
int es_primo(int n) {
    if (n <= 1) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    int limite = (int)sqrt(n);
    for (int i = 3; i <= limite; i += 2) {
        if (n % i == 0) return 0;
    }
    return 1;
}

void* contar_primos(void* arg) {
    int id_hilo = *(int*)arg;
    int bloque = TOTAL_NUMEROS / NUM_HILOS; // 2,500,000 números por hilo
    int inicio = id_hilo * bloque;
    int fin = (id_hilo == NUM_HILOS - 1) ? TOTAL_NUMEROS : inicio + bloque;

    for (int i = inicio; i < fin; i++) {
        if (es_primo(arreglo[i])) {
            // --- SECCIÓN CRÍTICA PROTEGIDA POR MUTEX ---
            // Cumple exactamente con el enunciado: mutex al operar sobre variable global
            pthread_mutex_lock(&mutex_primos);
            total_primos++;
            pthread_mutex_unlock(&mutex_primos);
        }
    }

    printf("[Hilo %d] Termino de revisar del indice %d al %d\n", id_hilo + 1, inicio, fin - 1);
    return NULL;
}

int main() {
    // Reservar memoria dinámica (heap) para 10 millones de enteros (~40 MB)
    arreglo = (int*)malloc(TOTAL_NUMEROS * sizeof(int));
    if (arreglo == NULL) {
        perror("Error al asignar memoria");
        return 1;
    }

    srand(time(NULL));
    printf("Generando %d de numeros aleatorios...\n", TOTAL_NUMEROS);
    for (int i = 0; i < TOTAL_NUMEROS; i++) {
        arreglo[i] = (rand() % 100000) + 1; // Números aleatorios entre 1 y 100,000
    }

    pthread_t hilos[NUM_HILOS];
    int ids[NUM_HILOS];
    pthread_mutex_init(&mutex_primos, NULL);

    printf("Iniciando busqueda con %d hilos...\n", NUM_HILOS);
    for (int i = 0; i < NUM_HILOS; i++) {
        ids[i] = i;
        pthread_create(&hilos[i], NULL, contar_primos, &ids[i]);
    }

    // Esperar a que los 4 hilos terminen
    for (int i = 0; i < NUM_HILOS; i++) {
        pthread_join(hilos[i], NULL);
    }

    printf("\nTotal de numeros primos encontrados: %ld\n", total_primos);

    // Liberar recursos
    pthread_mutex_destroy(&mutex_primos);
    free(arreglo);

    return 0;
}
