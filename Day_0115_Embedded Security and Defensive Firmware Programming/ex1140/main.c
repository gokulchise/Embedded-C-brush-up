#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    uint8_t a[16]={0}, b[16]={0}; assert(equal16(a,b));
    for(size_t i=0;i<16;++i) for(unsigned j=1;j<256;++j) {
        b[i]=(uint8_t)j; assert(!equal16(a,b)); b[i]=0;
    }
    puts("4080 single-byte differences: PASS");
    return 0;
}
