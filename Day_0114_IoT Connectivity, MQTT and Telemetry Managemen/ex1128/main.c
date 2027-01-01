#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned i=0;i<256;++i){uint8_t c=(uint8_t)i;bool ok=(i>=65&&i<=90)||(i>=97&&i<=122)||(i>=48&&i<=57)||i==47||i==95||i==45;assert(topic(&c,1)==ok);}puts("256 topic byte checks: PASS");
    return 0;
}
