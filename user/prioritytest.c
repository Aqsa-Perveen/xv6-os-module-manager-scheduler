#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  printf("=== Process Priority Test ===\n");

  printf("Setting priority to 10...\n");
  if (setpriority(10) == 0)
    printf("Priority 10: SUCCESS\n");
  else
    printf("Priority 10: FAILED\n");

  printf("Setting priority to 1...\n");
  if (setpriority(1) == 0)
    printf("Priority 1: SUCCESS\n");
  else
    printf("Priority 1: FAILED\n");

  printf("Testing invalid priority 0...\n");
  if (setpriority(0) == -1)
    printf("Priority 0: REJECTED\n");
  else
    printf("Priority 0: INCORRECTLY ACCEPTED\n");

  printf("Testing invalid priority 11...\n");
  if (setpriority(11) == -1)
    printf("Priority 11: REJECTED\n");
  else
    printf("Priority 11: INCORRECTLY ACCEPTED\n");

  printf("=== Test Completed ===\n");

  exit(0);
}
