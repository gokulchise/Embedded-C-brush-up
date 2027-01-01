#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#include <threads.h>
#include <limits.h>
typedef struct
{
    uint32_t pending;
} IrqReg;
void hardware_raise(IrqReg *r,uint32_t bits);
uint32_t snapshot(const IrqReg *r);
void acknowledge(IrqReg *r,uint32_t handled);
#endif
