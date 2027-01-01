#include "module.h"
#include <string.h>
#include <limits.h>

bool read_reg(Combined f,void *ctx,uint8_t addr,uint8_t reg,uint16_t *out)
{
    if(!f||!out||addr<8||addr>0x77)return false;
    uint8_t b[2]={0};
    if(f(ctx,addr,&reg,1,b,2)!=2)return false;
    *out=(uint16_t)(((uint16_t)b[0]<<8)|b[1]);return true;
}
