#include "module.h"
void hardware_raise(IrqReg *r,uint32_t bits)
{
    r->pending|=bits;
}
uint32_t snapshot(const IrqReg *r)
{
    return r->pending;
}
void acknowledge(IrqReg *r,uint32_t handled)
{
    r->pending&=~handled;
}
