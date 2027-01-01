#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { unsigned active; uint8_t count[4]; } Faults;
bool input(Faults *f,unsigned id,bool on);
#endif
