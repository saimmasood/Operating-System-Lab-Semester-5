1. Calculate π using 10 million iterations.
2. Find the number of available CPUs.
3. Create one child process per available CPU.
4. Assign each child a separate CPU.
5. Divide the iterations among children.
6. Collect their partial results.
7. Calculate the final value of π.



#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/wait.h>

int main()
{
    long int nsteps = 10000000;

    double dx = 1.0 / nsteps;

    cpu_set_t available;

    CPU_ZERO(&available);

    sched_getaffinity(0, sizeof(cpu_set_t), &available);

    int cpus[CPU_SETSIZE];

    int nproc = 0;

    for (int i = 0; i < CPU_SETSIZE; i++)
    {
        if (CPU_ISSET(i, &available))
        {
            cpus[nproc] = i;
            nproc++;
        }
    }

    printf("Available CPUs: %d\n", nproc);

    int pipes[CPU_SETSIZE][2];

    for (int p = 0; p < nproc; p++)
    {
        if (pipe(pipes[p]) == -1)
        {
            perror("pipe failed");
            return 1;
        }

        pid_t pid = fork();

        if (pid < 0)
        {
            perror("fork failed");
            return 1;
        }

        if (pid == 0)
        {
            close(pipes[p][0]);

            cpu_set_t set;

            CPU_ZERO(&set);

            CPU_SET(cpus[p], &set);

            if (sched_setaffinity(0, sizeof(cpu_set_t), &set) == -1)
            {
                perror("sched_setaffinity failed");
                _exit(1);
            }

            long int start = (nsteps * p) / nproc;

            long int stop = (nsteps * (p + 1)) / nproc;

            double partial_pi = 0.0;

            double x;

            for (long int i = start; i < stop; i++)
            {
                x = (i + 0.5) * dx;

                partial_pi += 4.0 / (1.0 + x * x);
            }

            write(pipes[p][1], &partial_pi, sizeof(double));

            close(pipes[p][1]);

            _exit(0);
        }

        else
        {
            close(pipes[p][1]);
        }
    }

    double pi = 0.0;

    double partial_pi;

    for (int p = 0; p < nproc; p++)
    {
        ssize_t bytes = read(pipes[p][0],
                             &partial_pi,
                             sizeof(double));

        if (bytes != sizeof(double))
        {
            fprintf(stderr, "Failed to receive result from child %d\n", p);
            close(pipes[p][0]);
            return 1;
        }

        pi += partial_pi;

        close(pipes[p][0]);
    }

    for (int p = 0; p < nproc; p++)
    {
        wait(NULL);
    }

    pi *= dx;

    printf("\nCalculated value of PI = %.10f\n", pi);

    return 0;
}
