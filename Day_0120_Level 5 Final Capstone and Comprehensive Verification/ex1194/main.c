#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned old=0;old<3;++old) for(unsigned m=0;m<3;++m) for(unsigned x=0;x<8;++x) {
        Monitor s={(Mode)old,false}; Snapshot a={(Mode)m,(x&1)!=0,(x&2)!=0,(uint16_t)((x&4)?500:0)};
        bool ok=(!(x&4)||(m==1&&(x&3)==3))&&!(old==2&&m==1);
        assert(check(&s,a)==ok); assert(check(&s,(Snapshot){STOPPED,true,true,0})==ok);
    } puts("72 invariant cases and sticky checks: PASS");
    return 0;
}
