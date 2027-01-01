#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned f=0;f<16;++f) for(unsigned m=0;m<16;++m) for(unsigned a=0;a<4;++a) { unsigned flags=f,out=99,found=f&m; bool ok=found&&(!(a&1)||found==m); assert(wait_bits(&flags,m,(a&1)!=0,(a&2)!=0,&out)==ok); assert(out==(ok?found:99)&&flags==(ok&&(a&2)?f&~found:f)); }
    puts("1024 event wait cases: PASS");
    return 0;
}
