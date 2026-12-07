#include "types.h"
#include "riscv.h"
#include "spinlock.h"
#include "defs.h"
#include "module.h"

static struct kernel_module modules[MAX_MODULES];
static int module_count;
static struct spinlock module_lock;

static int
monitor_init(void)
{
  printk("System Monitor: initialized\n");
  return 0;
}

static int
monitor_enable(void)
{
  printk("System Monitor: enabled\n");
  return 0;
}

static int
monitor_disable(void)
{
  printk("System Monitor: disabled\n");
  return 0;
}

static struct kernel_module monitor_module = {
  .name = "system-monitor",
  .state = MODULE_REGISTERED,
  .init = monitor_init,
  .enable = monitor_enable,
  .disable = monitor_disable,
};

void
moduleinit(void)
{
  initlock(&module_lock, "module");
  module_count = 0;

  if (module_register(&monitor_module) < 0)
    printk("Module Manager: registration failed\n");
}

int
module_register(struct kernel_module *module)
{
  int i;

  if (module == 0 || module->name[0] == '\0' ||
      module->init == 0 || module->enable == 0 ||
      module->disable == 0)
    return -1;

  for (i = 0; i < MODULE_NAME_LEN; i++) {
    if (module->name[i] == '\0')
      break;
  }

  if (i == MODULE_NAME_LEN)
    return -1;

  acquire(&module_lock);

  if (module_count >= MAX_MODULES) {
    release(&module_lock);
    return -1;
  }

  for (i = 0; i < module_count; i++) {
    if (strncmp(modules[i].name, module->name,
                MODULE_NAME_LEN) == 0) {
      release(&module_lock);
      return -1;
    }
  }

  safestrcpy(modules[module_count].name,
             module->name, MODULE_NAME_LEN);

  modules[module_count].state = MODULE_REGISTERED;
  modules[module_count].init = module->init;
  modules[module_count].enable = module->enable;
  modules[module_count].disable = module->disable;

  module_count++;

  release(&module_lock);

  return 0;
}
void
module_init_all(void)
{
  int i;
  int (*init_fn)(void);

  for (i = 0; i < module_count; i++) {
    acquire(&module_lock);

    if (modules[i].state != MODULE_REGISTERED) {
      release(&module_lock);
      continue;
    }

    init_fn = modules[i].init;

    release(&module_lock);

    if (init_fn() == 0) {
      acquire(&module_lock);
      modules[i].state = MODULE_INITIALIZED;
      release(&module_lock);
    }
  }
}
int
module_enable(char *name)
{
  int i;
  int (*enable_fn)(void);

  if (name == 0)
    return -1;

  acquire(&module_lock);

  for (i = 0; i < module_count; i++) {
    if (strncmp(modules[i].name, name,
                MODULE_NAME_LEN) == 0)
      break;
  }

  if (i == module_count) {
    release(&module_lock);
    return -1;
  }

  if (modules[i].state != MODULE_INITIALIZED &&
      modules[i].state != MODULE_DISABLED) {
    release(&module_lock);
    return -1;
  }

  enable_fn = modules[i].enable;

  release(&module_lock);

  if (enable_fn() != 0)
    return -1;

  acquire(&module_lock);
  modules[i].state = MODULE_ENABLED;
  release(&module_lock);

  return 0;
}
int
module_disable(char *name)
{
  int i;
  int (*disable_fn)(void);

  if (name == 0)
    return -1;

  acquire(&module_lock);

  for (i = 0; i < module_count; i++) {
    if (strncmp(modules[i].name, name,
                MODULE_NAME_LEN) == 0)
      break;
  }

  if (i == module_count) {
    release(&module_lock);
    return -1;
  }

  if (modules[i].state != MODULE_ENABLED) {
    release(&module_lock);
    return -1;
  }

  disable_fn = modules[i].disable;

  release(&module_lock);

  if (disable_fn() != 0)
    return -1;

  acquire(&module_lock);
  modules[i].state = MODULE_DISABLED;
  release(&module_lock);

  return 0;
}
void
module_test(void)
{
  printk("Module Test: starting\n");

  if (module_enable("system-monitor") == 0)
    printk("Module Test: enable successful\n");
  else
    printk("Module Test: enable failed\n");

  if (module_disable("system-monitor") == 0)
    printk("Module Test: disable successful\n");
  else
    printk("Module Test: disable failed\n");
}
void
module_list(void)
{
  int i;
  char *state;

  acquire(&module_lock);

  printk("\nRegistered Kernel Modules:\n");

  for (i = 0; i < module_count; i++) {
    switch (modules[i].state) {
    case MODULE_REGISTERED:
      state = "REGISTERED";
      break;
    case MODULE_INITIALIZED:
      state = "INITIALIZED";
      break;
    case MODULE_ENABLED:
      state = "ENABLED";
      break;
    case MODULE_DISABLED:
      state = "DISABLED";
      break;
    default:
      state = "UNKNOWN";
      break;
    }

    printk("Module: %s | State: %s\n",
           modules[i].name, state);
  }

  release(&module_lock);
}
