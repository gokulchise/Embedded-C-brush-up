#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(uint32_t v=0;v<65536U;++v){uint8_t b[4];size_t n=encode(v,b),used=0;uint32_t w=UINT32_MAX;assert(decode(b,n,&w,&used)&&w==v&&used==n);assert(!decode(b,n-1,&w,&used));}uint8_t b[4];uint32_t v;size_t u;assert(encode(268435455U,b)==4&&decode(b,4,&v,&u)&&v==268435455U);assert(!encode(268435456U,b));puts("65536 round trips and maximum: PASS");
    return 0;
}
