#ifndef EX1043_MODULE_H
#define EX1043_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct {uint16_t raw;uint32_t stamp;bool valid;} Sample;
bool latest(const Sample *s,uint32_t now,uint32_t limit,uint16_t *out);
#endif
