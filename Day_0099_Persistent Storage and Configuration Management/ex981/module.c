#include "module.h"

bool migrate(const uint8_t *a,size_t n,Config *out)
{
    if (!a || !out || !n) return false;
    Config c={0,10};
    if (a[0]==1 && n==3) { }
    else if (a[0]==2 && n==5) c.period=(uint16_t)(((unsigned)a[3]<<8)|a[4]);
    else return false;
    c.threshold=(uint16_t)(((unsigned)a[1]<<8)|a[2]);
    if (c.threshold>4095 || !c.period || c.period>1000) return false;
    *out=c; return true;
}
