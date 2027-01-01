#include "module.h"
#include "demo.h"

typedef struct{unsigned unused;bool missed;} Reading;
typedef struct{unsigned stack,deadline,sticky;} Diag;
static bool inspect(Diag *d,const Reading a[3])
{
    if(!d||!a)return false;
    unsigned stack=0,deadline=0;
    for(unsigned i=0;i<3;++i){
        if(a[i].unused>4096)return false;
        if(a[i].unused<32)stack|=1U<<i;
        if(a[i].missed)deadline|=1U<<i;
    }
    d->stack=stack;d->deadline=deadline;d->sticky|=stack|deadline;return true;
}
void run_demo(void)
{
    unsigned checks=0;
    for(unsigned h=0;h<4096;++h){Diag d={0};unsigned x=h,sticky=0;
        for(unsigned j=0;j<4;++j){unsigned m=x%8;x/=8;Reading r[3];unsigned dm=(m+3)%8;
            for(unsigned i=0;i<3;++i)r[i]=(Reading){m&(1U<<i)?31U:32U,(dm&(1U<<i))!=0};
            CHECK(inspect(&d,r));sticky|=m|dm;CHECK(d.stack==m&&d.deadline==dm&&d.sticky==sticky);++checks;
        }
    }
    Diag d={1,2,3};Reading bad[3]={{0,false},{4097,false},{0,false}};CHECK(!inspect(&d,bad)&&d.stack==1&&d.deadline==2&&d.sticky==3);
    printf("%u diagnostic snapshots; rollback: PASS\n",checks);
}
