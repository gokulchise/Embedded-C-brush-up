#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned i=0;i<8;++i)for(unsigned j=0;j<8;++j)
    {First f={0};assert(capture(&f,i,100));assert(!capture(&f,j,200));assert(f.id==i&&f.tick==100);clear(&f);assert(capture(&f,j,200));}
    puts("64 first-fault pairs; explicit clear: PASS");
    return 0;
}
