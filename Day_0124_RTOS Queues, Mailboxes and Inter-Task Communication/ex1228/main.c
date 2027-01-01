#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<6561;++h)
    {
        Queue q=
        {
            0
        };
        uint8_t a[4]=
        {
            0
        };
        unsigned n=0,v=h;
        for(unsigned j=0;j<8;++j)
        {
            unsigned op=v%3;
            v/=3;
            if(op<2)
            {
                assert(send(&q,(uint8_t)j,op==1)==(n<4));
                if(n<4)
                {
                    if(op==1)
                    {
                        memmove(a+1,a,n);
                        a[0]=(uint8_t)j;
                    }
                    else a[n]=(uint8_t)j;
                    ++n;
                }
            }
            else
            {
                uint8_t out=255;
                assert(receive(&q,&out)==(n>0));
                if(n)
                {
                    assert(out==a[0]);
                    --n;
                    memmove(a,a+1,n);
                }
                else assert(out==255);
            }
            assert(q.n==n);
            for(unsigned i=0;i<n;++i)assert(q.a[(q.head+i)%4]==a[i]);
        }
    }
    puts("52488 deque steps: PASS");
    return 0;
}
