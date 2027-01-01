#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    /* Reference uses countdowns rather than timestamps. */
    unsigned checks=0;
    for(unsigned h=0;h<262144;++h) {
        Kernel k={.now=UINT32_MAX-2U}; unsigned state[3]={0},left[3]={0},ran[3]={0},cursor=0,code=h;
        for(unsigned j=0;j<6;++j) {
            unsigned op=code%8U; code/=8U;
            if(op<3) { unsigned id=op; bool ok=state[id]==0; assert(delay(&k,id,2)==ok); if(ok){state[id]=1;left[id]=2;} }
            else if(op<5) { unsigned id=op-3; bool ok=state[id]==0; assert(suspend(&k,id)==ok); if(ok) state[id]=2; }
            else if(op<7) { unsigned id=op-5; bool ok=state[id]==2; assert(resume(&k,id)==ok); if(ok) state[id]=0; }
            for(unsigned i=0;i<3;++i) if(state[i]==1&&!left[i]) state[i]=0;
            int ref=-1;
            if(state[0]==0) ref=0;
            else for(unsigned a=0;a<3;++a) { unsigned i=(cursor+a)%3; if(state[i]==0){ref=(int)i;break;} }
            assert(tick(&k)==ref);
            if(ref>=0){++ran[ref];if(ref>0) cursor=((unsigned)ref+1)%3;}
            for(unsigned i=0;i<3;++i) { assert((unsigned)k.task[i].state==state[i]&&k.task[i].ran==ran[i]); if(state[i]==1&&left[i])--left[i]; }
            assert(k.cursor==cursor&&k.now==UINT32_MAX-2U+j+1U); ++checks;
        }
    }
    Kernel k={0}; assert(suspend(&k,0)); assert(tick(&k)==1); assert(tick(&k)==2); assert(tick(&k)==1); assert(resume(&k,0)); assert(tick(&k)==0);
    assert(suspend(&k,0)); assert(tick(&k)==2); assert(suspend(&k,1)&&suspend(&k,2)); assert(tick(&k)==-1);
    printf("262144 histories; %u scheduler states; fairness and idle: PASS\n",checks);
    return 0;
}
