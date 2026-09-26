#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/wait.h>
#endif

static void esperar_dez_segundos(void) {
#ifdef _WIN32
    Sleep(10000);
#else
    sleep(10);
#endif
}

#ifdef _WIN32
static int executar_filho_windows(const char *executavel,
                                  const char *nome_filho,
                                  DWORD pid_pai,
                                  PROCESS_INFORMATION *processo) {
    STARTUPINFOA inicio;
    char linha_comando[1024];

    ZeroMemory(&inicio, sizeof(inicio));
    inicio.cb = sizeof(inicio);
    ZeroMemory(processo, sizeof(*processo));

    /* A linha de comando precisa ser uma string modificável para CreateProcess. */
    if (snprintf(linha_comando, sizeof(linha_comando),
                 "\"%s\" %s %lu", executavel, nome_filho,
                 (unsigned long)pid_pai) >= (int)sizeof(linha_comando)) {
        fprintf(stderr, "Caminho do executável muito longo.\n");
        return 0;
    }

    if (!CreateProcessA(NULL, linha_comando, NULL, NULL, FALSE, 0,
                        NULL, NULL, &inicio, processo)) {
        fprintf(stderr, "Erro ao criar %s (código %lu).\n",
                nome_filho, (unsigned long)GetLastError());
        return 0;
    }

    return 1;
}
#endif

int main(int argc, char *argv[]) {
#ifdef _WIN32
    DWORD pid_atual = GetCurrentProcessId();
    DWORD pid_pai = 0;
    PROCESS_INFORMATION processo1, processo2;
    char executavel[MAX_PATH];
    DWORD tamanho;

    /* Os filhos são novas instâncias do mesmo executável no Windows. */
    if (argc >= 2 && (strcmp(argv[1], "--filho1") == 0 ||
                      strcmp(argv[1], "--filho2") == 0)) {
        if (argc >= 3) {
            pid_pai = (DWORD)strtoul(argv[2], NULL, 10);
        }

        printf("[%s] PID: %lu | PPID (pai): %lu\n",
               strcmp(argv[1], "--filho1") == 0 ? "FILHO 1" : "FILHO 2",
               (unsigned long)pid_atual, (unsigned long)pid_pai);
        fflush(stdout);
        esperar_dez_segundos();
        return EXIT_SUCCESS;
    }

    tamanho = GetModuleFileNameA(NULL, executavel, sizeof(executavel));
    if (tamanho == 0 || tamanho >= sizeof(executavel)) {
        fprintf(stderr, "Não foi possível obter o caminho do executável.\n");
        return EXIT_FAILURE;
    }

    printf("=== Processo PAI iniciado ===\n");
    printf("PID do pai: %lu\n\n", (unsigned long)pid_atual);
    fflush(stdout);

    if (!executar_filho_windows(executavel, "--filho1", pid_atual, &processo1)) {
        return EXIT_FAILURE;
    }

    if (!executar_filho_windows(executavel, "--filho2", pid_atual, &processo2)) {
        WaitForSingleObject(processo1.hProcess, INFINITE);
        CloseHandle(processo1.hThread);
        CloseHandle(processo1.hProcess);
        return EXIT_FAILURE;
    }

    WaitForSingleObject(processo1.hProcess, INFINITE);
    WaitForSingleObject(processo2.hProcess, INFINITE);

    CloseHandle(processo1.hThread);
    CloseHandle(processo1.hProcess);
    CloseHandle(processo2.hThread);
    CloseHandle(processo2.hProcess);

    printf("\n[PAI] Ambos os filhos encerraram.\n");
    printf("[PAI] PID: %lu\n", (unsigned long)pid_atual);

#else
    pid_t pid1, pid2;
    pid_t pid_pai = getpid();
    (void)argc;
    (void)argv;

    printf("=== Processo PAI iniciado ===\n");
    printf("PID do pai: %ld\n\n", (long)pid_pai);
    fflush(stdout);

    pid1 = fork();
    if (pid1 < 0) {
        perror("Erro no fork 1");
        return EXIT_FAILURE;
    } else if (pid1 == 0) {
        printf("[FILHO 1] PID: %ld | PPID (pai): %ld\n",
               (long)getpid(), (long)getppid());
        fflush(stdout);
        esperar_dez_segundos();
        return EXIT_SUCCESS;
    }

    pid2 = fork();
    if (pid2 < 0) {
        perror("Erro no fork 2");
        waitpid(pid1, NULL, 0);
        return EXIT_FAILURE;
    } else if (pid2 == 0) {
        printf("[FILHO 2] PID: %ld | PPID (pai): %ld\n",
               (long)getpid(), (long)getppid());
        fflush(stdout);
        esperar_dez_segundos();
        return EXIT_SUCCESS;
    }

    if (waitpid(pid1, NULL, 0) < 0 || waitpid(pid2, NULL, 0) < 0) {
        perror("Erro ao aguardar os filhos");
        return EXIT_FAILURE;
    }

    printf("\n[PAI] Ambos os filhos encerraram.\n");
    printf("[PAI] PID: %ld\n", (long)getpid());
#endif

    return EXIT_SUCCESS;
}
