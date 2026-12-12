#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    printf("Usage: moddisable module-name\n");
    exit(1);
  }

  if (moddisable(argv[1]) < 0) {
    printf("moddisable: failed\n");
    exit(1);
  }

  exit(0);
}
