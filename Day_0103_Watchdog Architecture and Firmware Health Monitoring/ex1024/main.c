#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned m=0;m<16;++m)
    {
        unsigned ref=m;
        static const unsigned deps[4]={0,1,1,6};
        for(unsigned k=0;k<4;++k)
            for(unsigned i=0;i<4;++i) if(ref&deps[i]) ref|=1U<<i;
        assert(propagate(m)==ref);
    }
    puts("16 dependency failure masks: PASS");
    return 0;
}
