#ifndef EX1068_MODULE_H
#define EX1068_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { uint32_t psc,arr,hz; } Timer;
bool select_timer(uint32_t clk,uint32_t target,Timer *out);
#endif
