//statictical calculations using threads 



#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct Data
{
    int *numbers;
    int size;
    int result;
};

void* average(void* arg)
{
    struct Data* d = (struct Data*)arg;

    int sum = 0;

    for (int i = 0; i < d->size; i++)
    {
        sum += d->numbers[i];
    }

    d->result = sum / d->size;

    return NULL;
}

void* maximum(void* arg)
{
    struct Data* d = (struct Data*)arg;

    int max = d->numbers[0];

    for (int i = 1; i < d->size; i++)
    {
        if (d->numbers[i] > max)
        {
            max = d->numbers[i];
        }
    }

    d->result = max;

    return NULL;
}

void* minimum(void* arg)
{
    struct Data* d = (struct Data*)arg;

    int min = d->numbers[0];

    for (int i = 1; i < d->size; i++)
    {
        if (d->numbers[i] < min)
        {
            min = d->numbers[i];
        }
    }

    d->result = min;

    return NULL;
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        printf("Please enter numbers as command line arguments\n");
        return 1;
    }

    int size = argc - 1;

    int* numbers = malloc(size * sizeof(int));

    for (int i = 0; i < size; i++)
    {
        numbers[i] = atoi(argv[i + 1]);
    }

    struct Data avg, max, min;

    avg.numbers = numbers;
    avg.size = size;

    max.numbers = numbers;
    max.size = size;

    min.numbers = numbers;
    min.size = size;

    pthread_t t1, t2, t3;

    pthread_create(&t1, NULL, average, &avg);
    pthread_create(&t2, NULL, maximum, &max);
    pthread_create(&t3, NULL, minimum, &min);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("The average value is %d\n", avg.result);
    printf("The minimum value is %d\n", min.result);
    printf("The maximum value is %d\n", max.result);

    free(numbers);

    return 0;
}
