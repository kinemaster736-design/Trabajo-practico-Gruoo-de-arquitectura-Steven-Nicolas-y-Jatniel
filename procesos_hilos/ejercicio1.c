#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main() {
    pid_t pids[3];
    // Códigos de salida distintos para cada hijo
    int codigos_salida[3] = {10, 20, 30}; 

    printf("Proceso PADRE iniciado (PID: %d)\n\n", getpid());

    // Crear 3 procesos hijos
    for (int i = 0; i < 3; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("Error al crear proceso hijo");
            exit(1);
        } 
        else if (pids[i] == 0) {
            // --- CÓDIGO DEL PROCESO HIJO ---
            // Semilla única por hijo usando tiempo actual + su propio PID
            srand(time(NULL) ^ getpid()); 
            int tiempo = (rand() % 3) + 1; // Aleatorio entre 1 y 3 segundos

            printf("[Hijo %d] Mi PID: %d | PID Padre: %d | Dormire %d segundos...\n", 
                   i + 1, getpid(), getppid(), tiempo);
            
            sleep(tiempo);
            
            // Termina devolviendo su código distinto
            exit(codigos_salida[i]); 
        }
    }

    // --- CÓDIGO DEL PROCESO PADRE ---
    int estado;
    pid_t pid_terminado;

    printf("\n--- Orden de finalizacion ---\n");
    // Esperar a que terminen los 3 hijos en el orden en que vayan acabando
    for (int i = 0; i < 3; i++) {
        pid_terminado = wait(&estado); // Espera a cualquier hijo que termine primero

        if (WIFEXITED(estado)) {
            int codigo = WEXITSTATUS(estado);
            printf("%d. Termino el hijo con PID %d | Codigo de salida: %d\n", 
                   i + 1, pid_terminado, codigo);
        }
    }

    return 0;
}

