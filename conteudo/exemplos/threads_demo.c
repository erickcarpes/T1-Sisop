#include <stdio.h>
#include <pthread.h>

#define N 1000000

long contador = 0;                     /* variável GLOBAL compartilhada */
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void *sem_mutex(void *arg) {
    for (long i = 0; i < N; i++) contador++;   /* corrida! */
    return NULL;
}

void *com_mutex(void *arg) {
    for (long i = 0; i < N; i++) {
        pthread_mutex_lock(&m);
        contador++;
        pthread_mutex_unlock(&m);
    }
    return NULL;
}

int main(void) {
    pthread_t t1, t2;

    contador = 0;
    pthread_create(&t1, NULL, sem_mutex, NULL);
    pthread_create(&t2, NULL, sem_mutex, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("SEM mutex: contador = %ld  (esperado 2000000) -> %s\n",
           contador, contador == 2L * N ? "ok" : "ATUALIZACAO PERDIDA!");

    contador = 0;
    pthread_create(&t1, NULL, com_mutex, NULL);
    pthread_create(&t2, NULL, com_mutex, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("COM mutex: contador = %ld  (esperado 2000000) -> %s\n",
           contador, contador == 2L * N ? "ok" : "ATUALIZACAO PERDIDA!");

    return 0;
}
