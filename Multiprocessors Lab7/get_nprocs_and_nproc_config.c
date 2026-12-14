// checking the currently available and the configured (all) cpus  

#include <sys/sysinfo.h>
#include <stdio.h>

int main()
{
    printf("Configured processors: %d\n",
           get_nprocs_conf());

    printf("Available processors: %d\n",
           get_nprocs());

    return 0;
}