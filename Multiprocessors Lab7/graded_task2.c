// Child1 will  Calculate average
// c 2	will Find minimum and maximum
// c 3	Sort numbers in ascending order




#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <sched.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage: ./task2 num1 num2 num3 ...\n");
        return 1;
    }

    int n = argc - 1;

    int arr[n];

    for (int i = 0; i < n; i++)
    {
        arr[i] = atoi(argv[i + 1]);
    }

    cpu_set_t available;

    CPU_ZERO(&available);

    sched_getaffinity(0, sizeof(cpu_set_t), &available);

    int cpus[CPU_SETSIZE];

    int count = 0;

    for (int i = 0; i < CPU_SETSIZE; i++)
    {
        if (CPU_ISSET(i, &available))
        {
            cpus[count] = i;
            count++;
        }
    }

    if (count < 3)
    {
        printf("At least 3 available CPUs are required.\n");
        return 1;
    }

    for (int child = 0; child < 3; child++)
    {
        pid_t pid = fork();

        if (pid < 0)
        {
            perror("fork failed");
            return 1;
        }

        if (pid == 0)
        {
            cpu_set_t set;

            CPU_ZERO(&set);

            CPU_SET(cpus[child], &set);

            if (sched_setaffinity(0, sizeof(cpu_set_t), &set) == -1)
            {
                perror("sched_setaffinity failed");
                exit(1);
            }

            printf("\nChild %d running on CPU %d\n",
                   child + 1, sched_getcpu());

            if (child == 0)
            {
                int sum = 0;

                for (int i = 0; i < n; i++)
                {
                    sum += arr[i];
                }

                double avg = (double)sum / n;

                printf("Average = %.2f\n", avg);
            }

            else if (child == 1)
            {
                int min = arr[0];
                int max = arr[0];

                for (int i = 1; i < n; i++)
                {
                    if (arr[i] < min)
                    {
                        min = arr[i];
                    }

                    if (arr[i] > max)
                    {
                        max = arr[i];
                    }
                }

                printf("Minimum = %d\n", min);

                printf("Maximum = %d\n", max);
            }

            else if (child == 2)
            {
                int temp;

                for (int i = 0; i < n - 1; i++)
                {
                    for (int j = 0; j < n - i - 1; j++)
                    {
                        if (arr[j] > arr[j + 1])
                        {
                            temp = arr[j];

                            arr[j] = arr[j + 1];

                            arr[j + 1] = temp;
                        }
                    }
                }

                printf("Sorted list: ");

                for (int i = 0; i < n; i++)
                {
                    printf("%d ", arr[i]);
                }

                printf("\n");
            }

            exit(0);
        }
    }

    for (int i = 0; i < 3; i++)
    {
        wait(NULL);
    }

    return 0;
}
