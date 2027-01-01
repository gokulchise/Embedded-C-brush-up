#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool read_regs(const uint16_t map[8],unsigned addr,unsigned qty,uint16_t *out);
#endif
