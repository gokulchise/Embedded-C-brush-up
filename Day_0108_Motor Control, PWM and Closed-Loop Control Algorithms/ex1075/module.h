#ifndef EX1075_MODULE_H
#define EX1075_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { int32_t integral; uint16_t prev; bool valid; } PID;
bool step(PID *p,uint16_t target,uint16_t measure,uint16_t *out);
#endif
