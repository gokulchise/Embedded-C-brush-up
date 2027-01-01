#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef enum { NORMAL, DEGRADED, LOCKED } Mode;
typedef struct { Mode mode; unsigned warnings; } Control;
void event(Control *c,bool critical);
bool reset(Control *c,bool clear,bool authorized);
#endif
