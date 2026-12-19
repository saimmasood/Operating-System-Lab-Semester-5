// - Display available CPUs.
// - Let the user select a CPU.
// - Accept a Linux command.
// - Execute that command on the selected CPU.




#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <sched.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main()
{
    cpu_set_t set;

    CPU_ZERO(&set);

    sched_getaffinity(0, sizeof(cpu_set_t), &set);

    int count = CPU_COUNT(&set);

    printf("Available CPUs: %d\n", count);

    printf("Allowed CPU numbers: ");

    for (int i = 0; i < CPU_SETSIZE; i++)
    {
        if (CPU_ISSET(i, &set))
        {
            printf("%d ", i);
        }
    }

    int cpu;

    printf("\nSelect CPU: ");
    scanf("%d", &cpu);

    if (cpu < 0 || cpu >= CPU_SETSIZE || !CPU_ISSET(cpu, &set))
    {
        printf("Invalid CPU selection!\n");
        return 1;
    }

    getchar();

    char command[200];

    printf("Enter command: ");
    fgets(command, sizeof(command), stdin);

    command[strcspn(command, "\n")] = '\0';

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork failed");
        return 1;
    }

    if (pid == 0)
    {
        CPU_ZERO(&set);

        CPU_SET(cpu, &set);

        if (sched_setaffinity(0, sizeof(cpu_set_t), &set) == -1)
        {
            perror("sched_setaffinity failed");
            exit(1);
        }

        printf("\nExecuting command on CPU %d\n", cpu);

        execl("/bin/sh", "sh", "-c", command, (char *)NULL);

        perror("exec failed");
        exit(1);
    }
    else
    {
        wait(NULL);
    }

    return 0;
}
