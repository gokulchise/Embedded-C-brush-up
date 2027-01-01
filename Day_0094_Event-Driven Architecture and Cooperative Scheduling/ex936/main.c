#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned ch[6]; uint16_t value[6]; size_t n; } Trace;
static void record(void *ctx,unsigned ch,uint16_t value) { Trace *t=ctx; assert(t->n<6); t->ch[t->n]=ch; t->value[t->n++]=value; }
int main(void)
{
    unsigned cases=0;
    for(unsigned a=0;a<=2;++a) for(unsigned b=0;b<=2;++b) for(unsigned c=0;c<=2;++c)
    for(size_t budget=0;budget<=7;++budget) for(unsigned next=0;next<2;++next) for(unsigned streak=0;streak<=3;++streak) {
        Loop l={.streak=streak,.next=next}; Trace t={0}; unsigned n[3]={a,b,c}, left[3]={a,b,c};
        for(unsigned ch=0;ch<3;++ch) for(unsigned i=0;i<n[ch];++i) assert(post(&l,ch,(uint16_t)(ch*100U+i)));
        size_t count=run(&l,budget,record,&t); size_t expected=a+b+c; if(expected>budget) expected=budget;
        assert(count==expected && t.n==count);
        unsigned s=streak,p=next;
        for(size_t i=0;i<t.n;++i) {
            unsigned ch=3;
            if(left[0] && (!(left[1]+left[2]) || s<3)) { ch=0; s=(left[1]+left[2])?s+1U:0U; }
            else { s=0; if(left[p+1U]) ch=p+1U; else if(left[2U-p]) ch=2U-p; if(ch<3) p=2U-ch; }
            assert(ch<3 && t.ch[i]==ch); assert(t.value[i]==ch*100U+n[ch]-left[ch]); --left[ch];
        }
        for(unsigned ch=0;ch<3;++ch) assert(l.q[ch].n==left[ch]);
        ++cases;
    }
    Loop l={0}; Trace t={0}; assert(post(&l,0,1)); assert(post(&l,0,2)); assert(!post(&l,0,3)); assert(l.rejected==1);
    l.rejected=UINT32_MAX; assert(!post(&l,0,4)); assert(l.rejected==UINT32_MAX); assert(!post(&l,3,0));
    assert(run(&l,2,record,&t)==2 && t.value[0]==1 && t.value[1]==2);
    printf("%u occupancy/budget/cursor/streak configurations; FIFO and overflow: PASS\n",cases);
    return 0;
}
