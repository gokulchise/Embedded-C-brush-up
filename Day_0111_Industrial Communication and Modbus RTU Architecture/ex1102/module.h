#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
unsigned write_many(uint16_t map[4],unsigned addr,unsigned qty,const uint16_t *values);
#endif
