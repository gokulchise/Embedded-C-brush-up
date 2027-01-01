#ifndef EX1055_MODULE_H
#define EX1055_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct{bool active;unsigned n;} Alarm;
bool feed(Alarm *a,uint16_t raw);
#endif
