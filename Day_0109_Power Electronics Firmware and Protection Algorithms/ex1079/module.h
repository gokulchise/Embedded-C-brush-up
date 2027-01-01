#ifndef EX1079_MODULE_H
#define EX1079_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { bool latched; } Trip;
void sample(Trip *t,unsigned current,bool hw);
bool reset(Trip *t,unsigned current,bool hw);
#endif
