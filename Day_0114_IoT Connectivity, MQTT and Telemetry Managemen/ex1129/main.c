#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    uint8_t p[32];memset(p,0x5A,sizeof p);for(size_t n=0;n<=32;++n)for(size_t cap=0;cap<=46;++cap){uint8_t out[46];memset(out,0xAA,sizeof out);size_t r=publish(p,n,out,cap);assert(r==(cap>=14+n?14+n:0));if(r){assert(out[0]==0x30&&out[1]==12+n&&out[3]==10&&!memcmp(out+4,"sensor/raw",10)&&!memcmp(out+14,p,n));}else assert(out[0]==0xAA);}puts("1551 PUBLISH capacity cases: PASS");
    return 0;
}
