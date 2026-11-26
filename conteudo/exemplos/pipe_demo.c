#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main(void) {
    int fd[2];
    pipe(fd);                          /* cria o canal: fd[0]=ler, fd[1]=escrever */

    if (fork() == 0) {                 /* FILHO */
        close(fd[0]);                  /* não vai ler -> fecha a leitura */
        const char *msg = "ola pai, aqui e o filho";
        write(fd[1], msg, strlen(msg));/* joga os bytes no cano */
        close(fd[1]);                  /* terminou -> fecha a escrita (EOF) */
    } else {                           /* PAI */
        close(fd[1]);                  /* não vai escrever -> fecha a escrita */
        char buf[64];
        ssize_t n = read(fd[0], buf, sizeof(buf) - 1);  /* bloqueia até chegar dado */
        buf[n] = '\0';
        printf("PAI recebeu pelo pipe: \"%s\" (%zd bytes)\n", buf, n);
        close(fd[0]);
        wait(NULL);
    }
    return 0;
}
