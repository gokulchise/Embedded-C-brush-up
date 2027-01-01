#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef void (*Hook)(void *, unsigned);
typedef struct { unsigned state; Hook hook; void *ctx; } Machine;
bool change(Machine *m, unsigned next);
#endif
