#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(int a=-128;a<=127;++a) for(int b=-128;b<=127;++b) {
        int exp=a+b;
        while(exp>127) --exp;
        while(exp<-128) ++exp;
        assert(sat_add((int8_t)a,(int8_t)b)==exp);
    }
    puts("65536 signed addition pairs: PASS");
    return 0;
}
