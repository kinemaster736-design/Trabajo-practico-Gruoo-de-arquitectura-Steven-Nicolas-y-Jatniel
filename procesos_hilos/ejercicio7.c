#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>
#include <time.h>

#define TOTAL_ELEMENTOS 10000000 // 10 millones
#define DURACION_MINIMA 21       // Más de 20 segundos según enunciado

// Variables para el Proceso Hijo 1 (Fechas)
volatile int ejecutando_fechas = 1;

void* hilo_fecha_consola(void* arg) {
    while (ejecutando_fechas) {
        time_t ahora = time(NULL);
        struct tm *t = localtime(&ahora);
        printf("[P1 - Hilo Consola] Fecha y hora: %02d/%02d/%d %02d:%02d:%02d\n",
               t->tm_mday, t->tm_mon + 1, t->tm_year + 1900,
               t->tm_hour, t->tm_min, t->tm_sec);
        sleep(2);
    }
    return NULL;
}

void* hilo_fecha_archivo(void* arg) {
    while (ejecutando_fechas) {
        FILE *archivo = fopen("registro_fechas.txt", "a");
        if (archivo != NULL) {
            time_t ahora = time(NULL);
            struct tm *t = localtime(&ahora);
            fprintf(archivo, "Fecha y hora: %02d/%02d/%d %02d:%02d:%02d\n",
                    t->tm_mday, t->tm_mon + 1, t->tm_year + 1900,
                    t->tm_hour, t->tm_min, t->tm_sec);
            fclose(archivo);
        }
        sleep(3);
    }
    return NULL;
}

// Variables para el Proceso Hijo 2 (Búsqueda en 10M)
int *datos;
int numero_buscar;
int encontrado_global = 0;
long indice_encontrado = -1;
pthread_mutex_t mutex_busqueda = PTHREAD_MUTEX_INITIALIZER;

void* hilo_buscar(void* arg) {
    int id = *(int*)arg;
    long mitad = TOTAL_ELEMENTOS / 2;
    long inicio = (id == 0) ? 0 : mitad;
    long fin = (id == 0) ? mitad : TOTAL_ELEMENTOS;

    for (long i = inicio; i < fin; i++) {
        // Si el otro hilo ya lo encontró, detenemos la búsqueda
        if (encontrado_global) break;

        if (datos[i] == numero_buscar) {
            pthread_mutex_lock(&mutex_busqueda);
            if (!encontrado_global) {
                encontrado_global = 1;
                indice_encontrado = i;
                printf("\n>>> [P2 - Hilo %d] Numero %d ENCONTRADO en la posicion %ld <<<\n\n", 
                       id + 1, numero_buscar, i);
            }
            pthread_mutex_unlock(&mutex_busqueda);
            break;
        }
    }
    return NULL;
}

int main() {
    int x;
    time_t tiempo_inicio = time(NULL);

    printf("Introduce el numero entero 'x' a buscar (ej. entre 1 y 1000000): ");
    scanf("%d", &x);

    printf("\nIniciando programa (durara al menos %d segundos)...\n\n", DURACION_MINIMA);

    pid_t pid1 = fork();

    if (pid1 == 0) {
        // --- PROCESO HIJO 1: 2 hilos para fechas ---
        pthread_t h_consola, h_archivo;
        pthread_create(&h_consola, NULL, hilo_fecha_consola, NULL);
        pthread_create(&h_archivo, NULL, hilo_fecha_archivo, NULL);

        // Mantener activos los hilos durante 21 segundos (> 20s)
        sleep(DURACION_MINIMA);
        ejecutando_fechas = 0;

        pthread_join(h_consola, NULL);
        pthread_join(h_archivo, NULL);
        printf("[P1] Proceso de fechas finalizado.\n");
        exit(0);
    }

    pid_t pid2 = fork();

    if (pid2 == 0) {
        // --- PROCESO HIJO 2: 2 hilos para buscar 'x' en 10 millones ---
        datos = (int*)malloc(TOTAL_ELEMENTOS * sizeof(int));
        if (!datos) {
            perror("Error de memoria");
            exit(1);
        }

        srand(time(NULL) ^ getpid());
        for (long i = 0; i < TOTAL_ELEMENTOS; i++) {
            datos[i] = (rand() % 1000000) + 1;
        }
        numero_buscar = x;

        pthread_t h_busq[2];
        int ids[2] = {0, 1};

        pthread_create(&h_busq[0], NULL, hilo_buscar, &ids[0]);
        pthread_create(&h_busq[1], NULL, hilo_buscar, &ids[1]);

        pthread_join(h_busq[0], NULL);
        pthread_join(h_busq[1], NULL);

        if (!encontrado_global) {
            printf("\n>>> [P2] El numero %d NO aparecio en los 10 millones de elementos <<<\n\n", x);
        }

        free(datos);
        printf("[P2] Proceso de busqueda finalizado.\n");
        exit(0);
    }

    // --- PROCESO PADRE ---
    wait(NULL);
    wait(NULL);

    // Asegurar que la ejecución total supere los 20 segundos
    long transcurrido = time(NULL) - tiempo_inicio;
    if (transcurrido < DURACION_MINIMA) {
        sleep(DURACION_MINIMA - transcurrido);
    }

    printf("\n[Padre] Programa terminado. Tiempo total de ejecucion: %ld segundos.\n", 
           time(NULL) - tiempo_inicio);
    return 0;
}
