#ifndef EX1094_MODULE_H
#define EX1094_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { bool active; uint32_t start,duration; } Timer;
bool wake_delay(const Timer *a,size_t n,uint32_t now,uint32_t max,uint32_t *out);
#endif
