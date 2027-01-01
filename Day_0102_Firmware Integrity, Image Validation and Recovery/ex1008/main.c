#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    uint8_t a[32]={0},b[32]={0};assert(equal_digest(a,b));for(unsigned i=0;i<32;++i)for(unsigned j=1;j<256;++j){b[i]=(uint8_t)j;assert(!equal_digest(a,b));b[i]=0;}assert(!equal_digest(NULL,b));puts("8160 digest differences rejected: PASS");
    return 0;
}
