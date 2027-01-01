#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef struct { unsigned next; } Arbiter;
bool select_ready(Arbiter *a,unsigned mask,unsigned *out);
#endif
