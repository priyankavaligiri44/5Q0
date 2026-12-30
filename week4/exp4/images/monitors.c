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