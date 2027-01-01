#include "module.h"

bool persist(Backend b,uint16_t v,bool *dirty)
{
    if (!dirty || !b.write || !b.read) return false;
    uint8_t a[2]={(uint8_t)(v>>8),(uint8_t)v}, r[2];
    if (!b.write(b.ctx,a,2) || !b.read(b.ctx,r,2) || memcmp(a,r,2)!=0) return false;
    *dirty=false; return true;
}
