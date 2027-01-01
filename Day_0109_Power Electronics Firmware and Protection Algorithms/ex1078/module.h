#ifndef EX1078_MODULE_H
#define EX1078_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { bool uv,ov; } Bus;
void sample(Bus *b,unsigned volts);
#endif
