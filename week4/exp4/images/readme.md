# Exp-4
## Semaphore 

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





![output](4-1a.png)

## monitors
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PORTS 2

pthread_mutex_t lock;
pthread_cond_t cond;
int available = MAX_PORTS;

void *access_port(void *arg)
{
    int id = *(int *)arg;

    pthread_mutex_lock(&lock);

    while(available == 0)
        pthread_cond_wait(&cond, &lock);

    available--;

    printf("Thread %d opened a port\n", id);

    pthread_mutex_unlock(&lock);

    sleep(2);

    pthread_mutex_lock(&lock);

    printf("Thread %d closed a port\n", id);

    available++;

    pthread_cond_signal(&cond);

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main()
{
    pthread_t t[5];
    int id[5], i;

    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cond, NULL);

    for(i = 0; i < 5; i++)
    {
        id[i] = i + 1;
        pthread_create(&t[i], NULL, access_port, &id[i]);
    }

    for(i = 0; i < 5; i++)
        pthread_join(t[i], NULL);

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond);

    return 0;
}


![ouput](4b-1.png)

