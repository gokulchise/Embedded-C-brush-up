#ifndef EX1053_MODULE_H
#define EX1053_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct{uint16_t raw;bool valid;} Gate;
bool accept(Gate *g,uint16_t raw,uint16_t max_delta);
#endif
