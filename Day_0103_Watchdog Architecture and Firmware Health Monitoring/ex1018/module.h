#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { unsigned required, votes; } Health;
bool vote(Health *h, unsigned id);
bool consume(Health *h);
#endif
