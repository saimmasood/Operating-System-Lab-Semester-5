//  getting the cpu which is currently executing the program/thread

#define _GNU_SOURCE

#include <sched.h>
#include <stdio.h>

int main()
{
    printf("Currently executing on CPU: %d\n",
           sched_getcpu());

    return 0;
}