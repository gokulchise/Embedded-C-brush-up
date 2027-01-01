#ifndef EX1048_MODULE_H
#define EX1048_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct {uint16_t x0,x1,y0,y1;} Cal;
bool configure(Cal *out,Cal c);
bool convert(const Cal *c,uint16_t x,uint16_t *out);
#endif
