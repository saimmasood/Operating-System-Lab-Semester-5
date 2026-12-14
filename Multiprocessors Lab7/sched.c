//  getting the cpu which is currently executing the program/thread

#define _GNU_SOURCE

#include <sched.h>
#include <stdio.h>

int main()
{
    printf("Currently executing on CPU: %d\n",
           sched_getcpu());
    
    printf("Current affinity or CPU's allowed : %d\n",
           sched_getaffinity());
    return 0;
}