#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned d=1;d<=8;++d) for(unsigned req=0;req<16;++req) { Lock s={0}; for(unsigned i=0;i<d;++i)assert(lock(&s)); for(unsigned i=0;i<req;++i) assert(!request(&s)); for(unsigned i=d;i>0;--i){bool dispatch=true; assert(unlock(&s,&dispatch)); assert(dispatch==(i==1&&req!=0));} assert(!s.depth&&!s.pending&&request(&s)); bool out=true;assert(!unlock(&s,&out)&&out); }
    puts("128 nested lock cases: PASS");
    return 0;
}
