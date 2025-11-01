#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int pipefd[2];
    pid_t pid;

    // Criação do pipe
    if (pipe(pipefd) == -1) {
        perror("Erro ao criar pipe");
        exit(EXIT_FAILURE);
    }

    // Criação do processo filho
    pid = fork();

    if (pid < 0) {
        perror("Erro no fork");
        exit(EXIT_FAILURE);
    }

    // Processo filho → CONSUMIDOR
    if (pid == 0) {
        close(pipefd[1]); // Fecha o lado de escrita
        char buffer[100];
        ssize_t bytes_lidos;

        printf("[Consumidor] Esperando mensagens...\n");

        // Lê mensagens até o pipe ser fechado
        while ((bytes_lidos = read(pipefd[0], buffer, sizeof(buffer)-1)) > 0) {
            buffer[bytes_lidos] = '\0'; // Finaliza string
            printf("[Consumidor] Recebeu: %s", buffer);
        }

        close(pipefd[0]);
        printf("[Consumidor] Fim das mensagens.\n");
        exit(EXIT_SUCCESS);
    }

    // Processo pai → PRODUTOR
    else {
        close(pipefd[0]); // Fecha o lado de leitura

        for (int i = 1; i <= 5; i++) {
            char mensagem[100];
            snprintf(mensagem, sizeof(mensagem), "Mensagem %d\n", i);
            write(pipefd[1], mensagem, strlen(mensagem));
            printf("[Produtor] Enviou: %s", mensagem);
            sleep(1); // Simula tempo de produção
        }

        close(pipefd[1]); // Fecha o lado de escrita (fim do pipe)
        wait(NULL); // Espera o filho terminar
        printf("[Produtor] Comunicação encerrada.\n");
    }

    return 0;
}
