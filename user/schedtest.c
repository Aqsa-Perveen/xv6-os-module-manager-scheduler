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
  printf("=== Priority Scheduler Test ===\n");

  setpriority(10);
  if (fork() == 0) {
    printf("HIGH priority process: STARTED\n");
    cpu_work();
    printf("HIGH priority process: FINISHED\n");
    exit(0);
  }

  setpriority(5);
  if (fork() == 0) {
    printf("MEDIUM priority process: STARTED\n");
    cpu_work();
    printf("MEDIUM priority process: FINISHED\n");
    exit(0);
  }

  setpriority(1);
  if (fork() == 0) {
    printf("LOW priority process: STARTED\n");
    cpu_work();
    printf("LOW priority process: FINISHED\n");
    exit(0);
  }

  wait(0);
  wait(0);
  wait(0);

  printf("=== Scheduler Test Completed ===\n");
  exit(0);
}
