#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef bool (*Write)(void *,bool);
typedef struct { Write write; void *ctx; bool on; } Output;
bool output_set(Output *o,bool on);
#endif
