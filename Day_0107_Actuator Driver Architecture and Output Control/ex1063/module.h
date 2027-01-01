#ifndef EX1063_MODULE_H
#define EX1063_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { bool on,locked; uint32_t stamp; } Guard;
bool step(Guard *g,bool request,uint32_t now);
bool reset(Guard *g,bool request);
#endif
