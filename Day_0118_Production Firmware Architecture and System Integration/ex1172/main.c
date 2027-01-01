#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned mode[2]; } Mock;
static bool read_mock(void *ctx,unsigned i,uint16_t *out) { Mock *m=ctx; *out=(uint16_t)(m->mode[i]==2?4096U:100U+i); return m->mode[i]!=1; }
int main(void)
{
    for(unsigned x=0;x<3;++x) for(unsigned y=0;y<3;++y) { Mock m={{x,y}}; Snapshot s={4,5,7}; bool ok=x==0&&y==0; assert(capture(&s,read_mock,&m)==ok); assert(s.a==(ok?100:4)&&s.b==(ok?101:5)&&s.rev==(ok?8U:7U)); }
    puts("9 snapshot backend combinations: PASS");
    return 0;
}
