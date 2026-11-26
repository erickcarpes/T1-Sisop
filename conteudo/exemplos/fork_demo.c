#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int x = 5;
    pid_t pid = fork();

    if (pid == 0) {
        x += 10;                       /* cópia PRIVADA do filho */
        printf("FILHO : retorno do fork = %d | x = %d | meu pid = %d\n",
               pid, x, getpid());
    } else {
        wait(NULL);                    /* pai espera o filho terminar */
        x *= 2;                        /* altera a cópia do PAI */
        printf("PAI   : retorno do fork = %d | x = %d | meu pid = %d\n",
               pid, x, getpid());
    }
    return 0;
}
