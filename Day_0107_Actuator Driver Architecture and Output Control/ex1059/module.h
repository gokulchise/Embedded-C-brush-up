#ifndef EX1059_MODULE_H
#define EX1059_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { bool on; uint32_t start,duration; } Pulse;
bool start(Pulse *p,uint32_t now,uint32_t duration);
bool step(Pulse *p,uint32_t now);
#endif
