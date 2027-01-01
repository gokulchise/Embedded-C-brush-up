#ifndef EX1054_MODULE_H
#define EX1054_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct{uint16_t last;unsigned run;bool stuck;} Detector;
bool feed(Detector *d,uint16_t x);
#endif
