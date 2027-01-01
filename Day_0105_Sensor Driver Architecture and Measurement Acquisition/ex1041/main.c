#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

static size_t rd(void *ctx,uint8_t *a,size_t n){
    const uint8_t p[]={0x80,0,0x7F,0xFF,0xFF,0xFF};
    size_t k=*(size_t*)ctx; assert(n==6); memcpy(a,p,k);return k;
}
int main(void){for(size_t k=0;k<=6;++k){Axes a={1,2,3};assert(acquire(rd,&k,&a)==(k==6));
    if(k==6)assert(a.x==-32768&&a.y==32767&&a.z==-1);else assert(a.x==1&&a.y==2&&a.z==3);
    }puts("7 burst lengths; coherent publication: PASS");}
