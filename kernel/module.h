#ifndef MODULE_H
#define MODULE_H

#define MODULE_NAME_LEN 32
#define MAX_MODULES     10

enum module_state {
  MODULE_REGISTERED,
  MODULE_INITIALIZED,
  MODULE_ENABLED,
  MODULE_DISABLED
};

struct kernel_module {
  char name[MODULE_NAME_LEN];
  enum module_state state;

  int (*init)(void);
  int (*enable)(void);
  int (*disable)(void);
};

#endif
