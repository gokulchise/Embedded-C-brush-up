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
        Command ref[4];
        unsigned n=0,code=h;
        for(unsigned j=0;j<8;++j)
        {
            unsigned op=code%3;
            code/=3;
            if(op<2)
            {
                Command c=
                {
                    j%3,op==0,j+1
                };
                assert(post(&q,c)==(n<4));
                if(n<4)ref[n++]=c;
            }
            else
            {
                Command c=
                {
                    99,false,99
                };
                assert(take(&q,&c)==(n>0));
                if(n)
                {
                    assert(c.id==ref[0].id&&c.start==ref[0].start&&c.delay==ref[0].delay);
                    --n;
                    memmove(ref,ref+1,n*sizeof(*ref));
                }
                else assert(c.id==99);
            }
            assert(q.n==n);
        }
    }
    puts("52488 timer command queue steps: PASS");
    return 0;
}
