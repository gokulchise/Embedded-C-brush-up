#ifndef EX1050_MODULE_H
#define EX1050_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct{uint16_t a[4];unsigned head,n;uint32_t sum;} Filter;
bool feed(Filter *f,uint16_t x,uint16_t *out);
#endif
