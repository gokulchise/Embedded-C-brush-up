#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { uint8_t streak; bool degraded; } BootHealth;
void watchdog_reset(BootHealth *b);
void healthy(BootHealth *b);
#endif
