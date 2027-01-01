#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct Meter Meter;
Meter *meter_acquire(void);
void meter_release(Meter *m);
bool meter_add(Meter *m, unsigned v);
unsigned meter_value(const Meter *m);
#endif
