#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned n=0;n<256;++n){Parser p={0};assert(feed(&p,0x30)==MORE);Result r=feed(&p,(uint8_t)n);if(n>32){assert(r==CLOSE&&feed(&p,0)==CLOSE);continue;}assert(r==(n?MORE:PACKET));for(unsigned j=0;j<n;++j)assert(feed(&p,(uint8_t)j)==(j+1==n?PACKET:MORE));assert(p.n==0);}puts("256 framing lengths: PASS");
    return 0;
}
