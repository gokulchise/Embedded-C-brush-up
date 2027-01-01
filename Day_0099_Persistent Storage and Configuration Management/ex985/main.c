#include "module.h"
#include <assert.h>
#include <stdio.h>

typedef struct { unsigned mode; uint8_t a[2]; } Mock;
static bool wr(void *ctx,const uint8_t *a,size_t n) { Mock *m=ctx; if(m->mode==1) return false; memcpy(m->a,a,n); return true; }
static bool rd(void *ctx,uint8_t *a,size_t n) { Mock *m=ctx; if(m->mode==2) return false; memcpy(a,m->a,n); if(m->mode==3) a[0]^=1U; return true; }
int main(void)
{
    for (unsigned mode=0;mode<4;++mode) {
        Mock m={.mode=mode}; Backend b={wr,rd,&m}; bool dirty=true;
        assert(persist(b,0x1234,&dirty)==(mode==0)); assert(dirty==(mode!=0));
    }
    puts("Write failure, read failure, mismatch and success: PASS");
    return 0;
}
