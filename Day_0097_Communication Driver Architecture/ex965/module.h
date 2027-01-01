#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned next; } Arb;
bool choose(Arb *a,unsigned mask,unsigned *out);

#endif
