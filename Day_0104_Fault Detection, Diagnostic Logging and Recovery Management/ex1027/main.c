#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    Faults f={0};
    for(unsigned i=0;i<300;++i)
        for(unsigned j=0;j<4;++j)
        {assert(input(&f,j,true));assert(input(&f,j,true));assert(input(&f,j,false));assert(f.count[j]==(i>=254?255U:i+1));}
    assert(!f.active&&!input(&f,4,true));
    puts("3600 fault updates; saturation and duplicate suppression: PASS");
    return 0;
}
