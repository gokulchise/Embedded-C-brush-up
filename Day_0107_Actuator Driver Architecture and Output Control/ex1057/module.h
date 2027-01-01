#ifndef EX1057_MODULE_H
#define EX1057_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef bool (*Write)(void *, bool);
typedef struct { bool active_low, on; Write write; void *ctx; } Output;
bool set(Output *o, bool on);
#endif
