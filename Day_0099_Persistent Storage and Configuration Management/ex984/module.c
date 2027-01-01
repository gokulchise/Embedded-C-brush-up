#include "module.h"

bool apply(Config *c,const uint8_t *a,size_t n)
{
    if (!c || (!a && n)) return false;
    Config t=*c; unsigned seen=0; size_t i=0;
    while (i<n) {
        if (n-i<2) return false;
        unsigned tag=a[i++], len=a[i++];
        if (tag<1 || tag>2 || (seen&(1U<<tag)) || len>n-i) return false;
        seen|=1U<<tag;
        if (tag==1 && len==2) { t.threshold=(uint16_t)(((unsigned)a[i]<<8)|a[i+1]); if (t.threshold>4095) return false; }
        else if (tag==2 && len==1 && a[i]<=1) t.enabled=a[i]!=0;
        else return false;
        i+=len;
    }
    *c=t; return true;
}
