# Experiment-4

## pthreads

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int arr[10] = {1,2,3,4,5,6,7,8,9,10};
int sum = 0;

pthread_mutex_t sum_mutex;

void *calculate(void *arg)
{
    int *range = (int *)arg;

    int start = range[0];
    int end = range[1];

    int local_sum = 0;

    for(int i = start; i < end; i++)
    {
        local_sum += arr[i];
        usleep(100000);
    }

    pthread_mutex_lock(&sum_mutex);
    sum += local_sum;
    pthread_mutex_unlock(&sum_mutex);

    printf("Thread calculated sum: %d\n", local_sum);

    return NULL;
}

int main()
{
    pthread_t t1, t2;

    int range1[2] = {0, 5};
    int range2[2] = {5, 10};

    pthread_mutex_init(&sum_mutex, NULL);

    pthread_create(&t1, NULL, calculate, range1);
    pthread_create(&t2, NULL, calculate, range2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Total sum of array: %d\n", sum);

    pthread_mutex_destroy(&sum_mutex);

    return 0;
}

![output](5a-1.png)
