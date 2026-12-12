#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    printf("Usage: modenable module-name\n");
    exit(1);
  }

  if (modenable(argv[1]) < 0) {
    printf("modenable: failed\n");
    exit(1);
  }

  exit(0);
}
