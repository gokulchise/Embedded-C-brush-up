#include "module.h"
#include <string.h>
#include <limits.h>

bool decode(Config *c,const uint8_t *a,size_t n)
{
    if(!c||(!a&&n))return false;
    Config t=*c;unsigned seen=0;size_t i=0;
    while(i<n){
        if(n-i<2)return false;
        unsigned tag=a[i++];size_t len=a[i++];
        if(len>n-i)return false;
        if(tag==1){if((seen&1U)||len!=2)return false;uint16_t v=(uint16_t)(((uint16_t)a[i]<<8)|a[i+1]);if(v>4095)return false;t.threshold=v;seen|=1;}
        else if(tag==2){if((seen&2U)||len!=1||a[i]>1)return false;t.enabled=a[i]!=0;seen|=2;}
        i+=len;
    }
    *c=t;return true;
}
