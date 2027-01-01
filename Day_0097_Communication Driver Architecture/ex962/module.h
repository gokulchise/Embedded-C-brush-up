#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef int (*Combined)(void *,uint8_t,const uint8_t *,size_t,uint8_t *,size_t);
bool read_reg(Combined f,void *ctx,uint8_t addr,uint8_t reg,uint16_t *out);

#endif
