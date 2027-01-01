#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef bool (*Write)(void *,bool);
typedef struct { Write write; void *ctx; bool active_low; } Pin;
bool pin_set(const Pin *p,bool on);
#endif
