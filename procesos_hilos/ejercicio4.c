#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_AUTOS 8
#define PLAZAS_DISPONIBLES 3

sem_t semaforo_plazas;

void* simular_auto(void* arg) {
    int id_auto = *(int*)arg;

    printf("Auto %d intentando entrar al estacionamiento...\n", id_auto);

    // Esperar por una plaza disponible (si el contador es 0, el hilo se bloquea)
    sem_wait(&semaforo_plazas);

    // --- DENTRO DEL ESTACIONAMIENTO ---
    printf(">>> Auto %d estacionado\n", id_auto);
    sleep(2); // Permanece estacionado 2 segundos
    printf("<<< Auto %d saliendo\n", id_auto);

    // Liberar la plaza (incrementa el contador del semáforo para que entre otro)
    sem_post(&semaforo_plazas);

    return NULL;
}

int main() {
    pthread_t autos[NUM_AUTOS];
    int ids[NUM_AUTOS];

    // Inicializar el semáforo:
    // 0 = compartido entre hilos del mismo proceso
    // PLAZAS_DISPONIBLES (3) = cantidad inicial de recursos disponibles
    sem_init(&semaforo_plazas, 0, PLAZAS_DISPONIBLES);

    printf("Estacionamiento abierto con %d plazas disponibles para %d autos.\n\n", 
           PLAZAS_DISPONIBLES, NUM_AUTOS);

    // Crear los 8 hilos (autos) al mismo tiempo
    for (int i = 0; i < NUM_AUTOS; i++) {
        ids[i] = i + 1;
        pthread_create(&autos[i], NULL, simular_auto, &ids[i]);
    }

    // Esperar a que todos los autos terminen su ciclo
    for (int i = 0; i < NUM_AUTOS; i++) {
        pthread_join(autos[i], NULL);
    }

    sem_destroy(&semaforo_plazas);
    printf("\nTodos los autos han pasado por el estacionamiento.\n");

    return 0;
}
