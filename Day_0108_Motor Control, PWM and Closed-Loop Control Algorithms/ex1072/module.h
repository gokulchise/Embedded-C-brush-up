#ifndef EX1072_MODULE_H
#define EX1072_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

bool rpm(uint32_t pulses,uint32_t ppr,uint32_t ms,uint32_t *out);
#endif
