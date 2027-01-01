#ifndef EX1074_MODULE_H
#define EX1074_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { int32_t integral; uint16_t kp,ki; } PI;
bool step(PI *p,int32_t error,uint16_t *out);
#endif
