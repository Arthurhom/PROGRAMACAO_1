#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid1, pid2;

    printf("=== Processo PAI iniciado ===\n");
    printf("PID do pai: %d\n\n", getpid());

    // Cria primeiro filho
    pid1 = fork();

    if (pid1 < 0) {
        perror("Erro no fork 1");
        exit(1);

    } else if (pid1 == 0) {
        // --- FILHO 1 ---
        printf("[FILHO 1] PID: %d | PPID (pai): %d\n", getpid(), getppid());
        sleep(1);
        exit(0);

    } else {
        // --- PAI cria segundo filho ---
        pid2 = fork();

        if (pid2 < 0) {
            perror("Erro no fork 2");
            exit(1);

        } else if (pid2 == 0) {
            // --- FILHO 2 ---
            printf("[FILHO 2] PID: %d | PPID (pai): %d\n", getpid(), getppid());
            sleep(1);
            exit(0);

        } else {
            // --- PAI aguarda os filhos ---
            waitpid(pid1, NULL, 0);
            waitpid(pid2, NULL, 0);
            printf("\n[PAI] Ambos os filhos encerraram.\n");
            printf("[PAI] PID: %d\n", getpid());
        }
    }

    return 0;
}