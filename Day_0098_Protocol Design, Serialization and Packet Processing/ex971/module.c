#include "module.h"
#include <string.h>
#include <limits.h>

bool encode(const uint8_t *a,size_t n,uint8_t *out,size_t cap,size_t *len)
{
    if((!a&&n)||!out||!len||n>MAX_RAW||cap<n+1)return false;
    size_t code=0,j=1;uint8_t c=1;
    for(size_t i=0;i<n;++i){if(a[i]==0){out[code]=c;code=j++;c=1;}else{out[j++]=a[i];++c;}}
    out[code]=c;*len=j;return true;
}
bool decode(const uint8_t *a,size_t n,uint8_t *out,size_t cap,size_t *len)
{
    if(!a||!out||!len||!n||n>MAX_ENC)return false;
    uint8_t tmp[MAX_RAW];size_t i=0,j=0;
    while(i<n){unsigned c=a[i++];if(!c||c-1U>n-i)return false;
        for(unsigned k=1;k<c;++k){if(!a[i]||j==MAX_RAW)return false;tmp[j++]=a[i++];}
        if(i<n){if(j==MAX_RAW)return false;tmp[j++]=0;}
    }
    if(j>cap)return false;
    memcpy(out,tmp,j);*len=j;return true;
}
