#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned id,priority,period,budget; } Task;
bool configure(Task *out,Task candidate);
#endif
