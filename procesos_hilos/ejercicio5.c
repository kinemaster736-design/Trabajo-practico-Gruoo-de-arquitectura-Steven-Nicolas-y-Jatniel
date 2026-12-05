#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pids[4];

    printf("[Padre PID %d] Creando 4 procesos hijos...\n\n", getpid());

    for (int i = 0; i < 4; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("Error en fork");
            exit(1);
        } 
        else if (pids[i] == 0) {
            // --- CÓDIGO DE CADA PROCESO HIJO ---
            if (i == 0) {
                // Primer hijo: solo imprime el mensaje pedido
                printf("[Hijo 1 - PID %d] proceso 1\n\n", getpid());
                exit(0);
            } 
            else if (i == 1) {
                // Segundo hijo: ejecuta 'ls -l'
                printf("[Hijo 2 - PID %d] Ejecutando 'ls -l':\n", getpid());
                execlp("ls", "ls", "-l", NULL);
                perror("Error en execlp ls");
                exit(1);
            } 
            else if (i == 2) {
                // Tercer hijo: ejecuta 'touch texto.txt'
                printf("[Hijo 3 - PID %d] Ejecutando 'touch texto.txt'...\n", getpid());
                execlp("touch", "touch", "texto.txt", NULL);
                perror("Error en execlp touch");
                exit(1);
            } 
            else if (i == 3) {
                // Cuarto hijo: ejecuta 'cat ejercicio5.c' (el propio archivo fuente)
                printf("\n[Hijo 4 - PID %d] Ejecutando 'cat ejercicio5.c':\n", getpid());
                execlp("cat", "cat", "ejercicio5.c", NULL);
                perror("Error en execlp cat");
                exit(1);
            }
        }
    }

    // El padre espera a que los 4 procesos terminen
    for (int i = 0; i < 4; i++) {
        wait(NULL);
    }

    printf("\n[Padre PID %d] Todos los procesos han finalizado.\n", getpid());
    return 0;
}
