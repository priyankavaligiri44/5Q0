#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t port;

void *access_port(void *arg)
{
    int id = *(int *)arg;

    sem_wait(&port);

    printf("Thread %d opened a port\n", id);
    sleep(2);
    printf("Thread %d closed the port\n", id);

    sem_post(&port);

    return NULL;
}

int main()
{
    pthread_t t[5];
    int id[5], i;

    sem_init(&port, 0, 2);

    for(i = 0; i < 5; i++)
    {
        id[i] = i + 1;
        pthread_create(&t[i], NULL, access_port, &id[i]);
    }

    for(i = 0; i < 5; i++)
        pthread_join(t[i], NULL);

    sem_destroy(&port);

    return 0;
}