#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  if (modlist() < 0)
    printf("modlist: system call failed\n");

  exit(0);
}
