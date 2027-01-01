#include "module.h"
#include <string.h>

bool fuse(bool va,uint16_t a,bool vb,uint16_t b,uint16_t *out)
{
    if(!out || !va || !vb || a>4095 || b>4095) return false;
    unsigned gap=a>b?a-b:b-a;
    if(gap>40) return false;
    *out=(uint16_t)(((uint32_t)a+b+1U)/2U);
    return true;
}
