#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef struct { bool busy, pending; unsigned active, deferred; } Controller;
bool submit(Controller *c, unsigned setpoint);
bool complete(Controller *c);
#endif
