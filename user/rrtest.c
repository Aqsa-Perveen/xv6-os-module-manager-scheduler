#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void
cpu_work(void)
{
  volatile int count = 0;

  for (volatile int i = 0; i < 10000000; i++)
    count++;
}

int
main(void)
{
  printf("=== Round Robin Test ===\n");

  setpriority(5);

  if (fork() == 0) {
    printf("Process A: STARTED\n");
    cpu_work();
    printf("Process A: FINISHED\n");
    exit(0);
  }

  if (fork() == 0) {
    printf("Process B: STARTED\n");
    cpu_work();
    printf("Process B: FINISHED\n");
    exit(0);
  }

  wait(0);
  wait(0);

  printf("=== Round Robin Test Completed ===\n");
  exit(0);
}
