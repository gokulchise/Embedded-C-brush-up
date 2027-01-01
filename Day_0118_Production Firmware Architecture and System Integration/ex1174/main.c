#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned r=0;r<4096;++r) { uint8_t a[5]; assert(encode((uint16_t)r,a)); assert(((unsigned)a[0]<<8|a[1])==r); assert(((unsigned)a[2]<<8|a[3])==(r*3300U+2047U)/4095U); assert((a[0]^a[1]^a[2]^a[3]^a[4])==0); }
    uint8_t a[5]={1,2,3,4,5}; assert(!encode(4096,a)&&a[4]==5); puts("4096 telemetry encodes; invalid input: PASS");
    return 0;
}
