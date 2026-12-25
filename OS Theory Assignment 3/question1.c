// Question#1: 
// Write a multithreaded program that calculates various statistical values for a list of numbers. This 
// program will be passed a series of numbers on the command line and will then create three 
// separate worker threads. One thread will determine the average of the numbers, the second will 
// determine the maximum value, and the third will determine the minimum value. For example, 
// suppose your program is passed the integers
// 90 81 78 95 79 72 85
// The program will report
// The average value is 82 
// The minimum value is 72
// The maximum value is 95
// The variables representing the average, minimum, and maximum values will be stored globally. 
// The worker threads will set these values, and the parent thread will output the values once the 
// workers have exited.




#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int average;
int minimum;
int maximum;

int numbers[100];
int count;

void *calculate_average(void *arg)
{
    int sum = 0;

    for (int i = 0; i < count; i++)
    {
        sum += numbers[i];
    }

    average = sum / count;

    pthread_exit(NULL);
}

void *calculate_minimum(void *arg)
{
    minimum = numbers[0];

    for (int i = 1; i < count; i++)
    {
        if (numbers[i] < minimum)
        {
            minimum = numbers[i];
        }
    }

    pthread_exit(NULL);
}

void *calculate_maximum(void *arg)
{
    maximum = numbers[0];

    for (int i = 1; i < count; i++)
    {
        if (numbers[i] > maximum)
        {
            maximum = numbers[i];
        }
    }

    pthread_exit(NULL);
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Please provide numbers as command-line arguments.\n");
        return 1;
    }

    count = argc - 1;

    if (count > 100)
    {
        printf("Maximum 100 numbers are allowed.\n");
        return 1;
    }

    for (int i = 0; i < count; i++)
    {
        numbers[i] = atoi(argv[i + 1]);
    }

    pthread_t thread1, thread2, thread3;

    pthread_create(&thread1, NULL, calculate_average, NULL);
    pthread_create(&thread2, NULL, calculate_minimum, NULL);
    pthread_create(&thread3, NULL, calculate_maximum, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);

    printf("The average value is %d\n", average);
    printf("The minimum value is %d\n", minimum);
    printf("The maximum value is %d\n", maximum);

    return 0;
}
