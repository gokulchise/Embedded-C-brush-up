#ifndef EX1052_MODULE_H
#define EX1052_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct{int32_t q;bool valid;} Filter;
bool feed(Filter *f,uint16_t x,uint16_t *out);
#endif
