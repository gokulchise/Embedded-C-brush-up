#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(unsigned a=0;a<=1100;a+=100) for(unsigned b=0;b<=1100;b+=100) for(unsigned c=0;c<=1100;c+=100) for(unsigned m=0;m<8;++m) {
        unsigned ref=0; if(!m&&a<=1000&&b<=1000&&c<=1000) { while(ref<a&&ref<b&&ref<c) ++ref; }
        assert(permit((uint16_t)a,(uint16_t)b,(uint16_t)c,m)==ref); ++cases;
    } printf("%u permission combinations: PASS\n",cases);
    return 0;
}
