#include "module.h"
#include <string.h>
#include <stdio.h>

size_t encode(uint32_t v,uint8_t out[4])
{
    if(!out||v>268435455U)return 0;
    size_t n=0;
    do{uint8_t b=(uint8_t)(v%128U);v/=128U;out[n++]=(uint8_t)(b|(v?128U:0U));}while(v);
    return n;
}
bool decode(const uint8_t *a,size_t n,uint32_t *out,size_t *used)
{
    if(!a||!out||!used)return false;
    uint32_t v=0;
    for(size_t i=0;i<n&&i<4;++i){
        uint8_t b=a[i]; v|=(uint32_t)(b&127U)<<(7U*i);
        if(!(b&128U)){if(i&&!(b&127U))return false;*out=v;*used=i+1;return true;}
    }
    return false;
}
