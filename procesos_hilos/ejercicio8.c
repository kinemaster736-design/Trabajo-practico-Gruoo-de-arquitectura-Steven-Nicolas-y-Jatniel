#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define TAM_BUFFER 5
#define ITEMS_POR_HILO 6 // Cada productor crea 6 items (12 en total entre los 2)

int buffer[TAM_BUFFER];
int entrada = 0; // Índice donde escriben los productores
int salida = 0;  // Índice donde leen los consumidores

sem_t espacios_vacios; // Iniciado en 5 (espacios libres en el buffer)
sem_t elementos_llenos; // Iniciado en 0 (elementos listos para consumir)
pthread_mutex_t mutex_buffer;

void* productor(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < ITEMS_POR_HILO; i++) {
        int dato = (rand() % 100) + 1;

        // 1. Esperar si el buffer está lleno (espacios_vacios == 0)
        sem_wait(&espacios_vacios);

        // 2. Bloquear el buffer para escribir de forma segura
        pthread_mutex_lock(&mutex_buffer);
        buffer[entrada] = dato;
        printf("[Productor %d] Inserto %d en pos [%d]\n", id, dato, entrada);
        entrada = (entrada + 1) % TAM_BUFFER; // Avance circular
        pthread_mutex_unlock(&mutex_buffer);

        // 3. Avisar que hay un nuevo elemento disponible
        sem_post(&elementos_llenos);

        usleep(300000); // Pausa de 0.3s para visualizar el flujo
    }
    return NULL;
}

void* consumidor(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < ITEMS_POR_HILO; i++) {
        // 1. Esperar si el buffer está vacío (elementos_llenos == 0)
        sem_wait(&elementos_llenos);

        // 2. Bloquear el buffer para leer de forma segura
        pthread_mutex_lock(&mutex_buffer);
        int dato = buffer[salida];
        printf("    ---> [Consumidor %d] Extrajo %d de pos [%d]\n", id, dato, salida);
        salida = (salida + 1) % TAM_BUFFER; // Avance circular
        pthread_mutex_unlock(&mutex_buffer);

        // 3. Avisar que se liberó un espacio en el buffer
        sem_post(&espacios_vacios);

        usleep(500000); // Pausa de 0.5s
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t prod[2], cons[2];
    int ids[2] = {1, 2};

    // Inicializar semáforos y mutex según el enunciado
    sem_init(&espacios_vacios, 0, TAM_BUFFER); // Iniciado en 5
    sem_init(&elementos_llenos, 0, 0);         // Iniciado en 0
    pthread_mutex_init(&mutex_buffer, NULL);

    printf("Iniciando Productor-Consumidor (Buffer circular de %d posiciones)...\n\n", TAM_BUFFER);

    for (int i = 0; i < 2; i++) {
        pthread_create(&prod[i], NULL, productor, &ids[i]);
        pthread_create(&cons[i], NULL, consumidor, &ids[i]);
    }

    for (int i = 0; i < 2; i++) {
        pthread_join(prod[i], NULL);
        pthread_join(cons[i], NULL);
    }

    sem_destroy(&espacios_vacios);
    sem_destroy(&elementos_llenos);
    pthread_mutex_destroy(&mutex_buffer);

    printf("\nProduccion y consumo completados sin desbordamientos.\n");
    return 0;
}
