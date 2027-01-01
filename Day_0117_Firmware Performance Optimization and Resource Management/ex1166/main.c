#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned expected[24],n; } Mock;
static void run_mock(void *ctx,unsigned i) { Mock *m=ctx; assert(m->n<24 && m->expected[m->n]==i); ++m->n; }
int main(void)
{
    for(unsigned a=0;a<=8;++a) for(unsigned b=0;b<=8;++b) for(unsigned c=0;c<=8;++c) for(unsigned start=0;start<3;++start) for(unsigned budget=0;budget<=25;++budget) {
        Scheduler s={.next=start}; assert(submit(&s,0,a)&&submit(&s,1,b)&&submit(&s,2,c));
        assert(!submit(&s,0,9)); Mock m={0}; unsigned ref[3]={a,b,c},cursor=start,n=0;
        while(n<budget && ref[0]+ref[1]+ref[2]) { if(ref[cursor]) { --ref[cursor]; m.expected[n++]=cursor; } cursor=(cursor+1)%3U; }
        assert(dispatch(&s,budget,run_mock,&m)==n && m.n==n);
        for(unsigned i=0;i<3;++i) assert(s.pending[i]==ref[i]);
        if(n) assert(s.next==cursor);
    }
    puts("56862 scheduler configurations; reference order: PASS");
    return 0;
}
