#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef struct { bool stable, candidate; uint32_t since; } Debounce;
bool sample(Debounce *d, bool raw, uint32_t now);
#endif
