//Estimating Pi Using Multiple Threads and Mutex





#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

pthread_mutex_t mutex;

double pi = 0;

struct Data
{
    long long start;
    long long end;
};

void* calculate(void* arg)
{
    struct Data* d = (struct Data*)arg;

    double sum = 0;

    for (long long i = d->start; i < d->end; i++)
    {
        if (i % 2 == 0)
        {
            sum += 1.0 / (2 * i + 1);
        }
        else
        {
            sum -= 1.0 / (2 * i + 1);
        }
    }

    pthread_mutex_lock(&mutex);

    pi += sum;

    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        printf("Usage: ./pi_mutex number_of_threads n\n");
        return 1;
    }

    int nthreads = atoi(argv[1]);
    long long n = atoll(argv[2]);

    if (nthreads <= 0 || n <= 100000 || n % nthreads != 0)
    {
        printf("Invalid input!\n");
        printf("n must be greater than 100000 and divisible by threads\n");
        return 1;
    }

    pthread_t threads[nthreads];

    struct Data data[nthreads];

    pthread_mutex_init(&mutex, NULL);

    long long terms = n / nthreads;

    for (int i = 0; i < nthreads; i++)
    {
        data[i].start = i * terms;
        data[i].end = (i + 1) * terms;

        pthread_create(
            &threads[i],
            NULL,
            calculate,
            &data[i]
        );
    }

    for (int i = 0; i < nthreads; i++)
    {
        pthread_join(threads[i], NULL);
    }

    pi = pi * 4;

    printf("Estimated value of Pi = %.15f\n", pi);

    pthread_mutex_destroy(&mutex);

    return 0;
}
