#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned checks=0;
    for(unsigned h=0;h<531441;++h)
    {
        Mutex m=
        {
            0
        };
        int owner=-1;
        bool waiting[3]=
        {
            false
        };
        unsigned code=h;
        for(unsigned j=0;j<6;++j)
        {
            unsigned op=code%9;
            code/=9;
            unsigned id=op%3;
            if(op<3)
            {
                Result r=owner==(int)id||waiting[id]?REJECTED:owner<0?ACQUIRED:WAITING;
                assert(lock(&m,id)==r);
                if(r==ACQUIRED)owner=(int)id;
                if(r==WAITING)waiting[id]=true;
            }
            else if(op<6)
            {
                bool ok=owner==(int)id;
                assert(unlock(&m,id)==ok);
                if(ok)
                {
                    owner=-1;
                    for(unsigned i=0;i<3;++i)if(waiting[i])
                    {
                        owner=(int)i;
                        waiting[i]=false;
                        break;
                    }
                }
            }
            else
            {
                assert(cancel(&m,id)==waiting[id]);
                waiting[id]=false;
            }
            int p=owner;
            for(unsigned i=0;i<3;++i)
            {
                assert(((m.wait&(1U<<i))!=0)==waiting[i]);
                if(waiting[i]&&(int)i<p)p=(int)i;
            }
            assert(m.owner==(unsigned)(owner+1)&&priority(&m)==p);
            ++checks;
        }
    }
    Mutex m=
    {
        0
    };
    assert(lock(&m,2)==ACQUIRED);
    assert(lock(&m,0)==WAITING);
    assert(priority(&m)==0);
    assert(cancel(&m,0));
    assert(priority(&m)==2);
    assert(unlock(&m,2));
    printf("531441 histories; %u mutex state checks: PASS\n",checks);
    return 0;
}
