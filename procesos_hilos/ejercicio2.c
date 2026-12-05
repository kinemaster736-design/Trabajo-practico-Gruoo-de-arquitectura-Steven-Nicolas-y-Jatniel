#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipe_padre_a_hijo[2]; // Tubería 1: Padre escribe, Hijo lee [0]
    int pipe_hijo_a_padre[2]; // Tubería 2: Hijo escribe, Padre lee [0]

    // Crear ambas tuberías antes del fork()
    if (pipe(pipe_padre_a_hijo) == -1 || pipe(pipe_hijo_a_padre) == -1) {
        perror("Error al crear las tuberias");
        exit(1);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Error en fork");
        exit(1);
    } 
    else if (pid == 0) {
        // --- CÓDIGO DEL PROCESO HIJO ---
        // Cerramos los extremos que el hijo no usa
        close(pipe_padre_a_hijo[1]); // No escribe en la tubería 1
        close(pipe_hijo_a_padre[0]); // No lee de la tubería 2

        int numeros_recibidos[10];
        read(pipe_padre_a_hijo[0], numeros_recibidos, sizeof(numeros_recibidos));
        close(pipe_padre_a_hijo[0]);

        int suma = 0;
        printf("[Hijo PID %d] Numeros recibidos: ", getpid());
        for (int i = 0; i < 10; i++) {
            printf("%d ", numeros_recibidos[i]);
            suma += numeros_recibidos[i];
        }
        printf("\n");

        float promedio = (float)suma / 10.0;

        // Enviar el promedio al padre por la segunda tubería
        write(pipe_hijo_a_padre[1], &promedio, sizeof(promedio));
        close(pipe_hijo_a_padre[1]);

        exit(0);
    } 
    else {
        // --- CÓDIGO DEL PROCESO PADRE ---
        // Cerramos los extremos que el padre no usa
        close(pipe_padre_a_hijo[0]); // No lee de la tubería 1
        close(pipe_hijo_a_padre[1]); // No escribe en la tubería 2

        int arreglo[10] = {15, 22, 8, 40, 10, 35, 18, 27, 12, 13};
        
        printf("[Padre PID %d] Enviando arreglo de 10 numeros al hijo...\n", getpid());
        write(pipe_padre_a_hijo[1], arreglo, sizeof(arreglo));
        close(pipe_padre_a_hijo[1]);

        // Esperar y leer el promedio que devuelve el hijo
        float resultado_promedio;
        read(pipe_hijo_a_padre[0], &resultado_promedio, sizeof(resultado_promedio));
        close(pipe_hijo_a_padre[0]);

        wait(NULL); // Esperar a que el hijo termine limpiamente
        printf("[Padre PID %d] Promedio recibido del hijo: %.2f\n", getpid(), resultado_promedio);
    }

    return 0;
}
