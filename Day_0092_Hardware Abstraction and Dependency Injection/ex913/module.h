#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef bool (*Transfer)(void *,uint8_t,const uint8_t *,size_t,uint8_t *,size_t);
typedef struct { Transfer transfer;void *ctx; } I2c;
bool read_reg(const I2c *i,uint8_t addr,uint8_t reg,uint8_t *out);
#endif
