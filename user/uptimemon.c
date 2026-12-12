#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    int ticks = uptime();

    printf("\n");
    printf("================================\n");
    printf("       SYSTEM UPTIME MONITOR\n");
    printf("================================\n");
    printf("System Uptime: %d ticks\n", ticks);
    printf("================================\n");

    exit(0);
}
