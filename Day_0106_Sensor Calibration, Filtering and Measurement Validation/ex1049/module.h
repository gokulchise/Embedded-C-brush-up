#ifndef EX1049_MODULE_H
#define EX1049_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct{uint16_t x[4],y[4];} Table;
bool configure(Table *out,const Table *t);
bool convert(const Table *t,uint16_t x,uint16_t *out);
#endif
