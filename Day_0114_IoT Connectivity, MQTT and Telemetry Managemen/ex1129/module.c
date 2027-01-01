#include "module.h"
#include <string.h>
#include <stdio.h>

size_t publish(const uint8_t *p,size_t n,uint8_t *out,size_t cap)
{
    if(!out||(!p&&n)||n>32||cap<14+n)return 0;
    uint8_t tmp[46]={0x30,(uint8_t)(12+n),0,10};
    memcpy(tmp+4,"sensor/raw",10);
    if(n)memcpy(tmp+14,p,n);
    memcpy(out,tmp,14+n);return 14+n;
}
