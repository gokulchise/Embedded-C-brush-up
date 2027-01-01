#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned head=0;head<4;++head)for(unsigned n=0;n<=4;++n)for(unsigned c=0;c<=5;++c)for(unsigned b=0;b<2;++b)
    {
        Queue q=
        {
            {
                10,20,30,40
            },head,n
        };
        uint16_t out[5]=
        {
            99,99,99,99,99
        };
        bool ok=c&&c<=n;
        assert(read(&q,out,c,b!=0)==ok);
        assert(q.n==(ok&&b?n-c:n)&&q.head==(ok&&b?(head+c)%4:head));
        for(unsigned i=0;i<5;++i)assert(out[i]==(ok&&i<c?(uint16_t)(10*((head+i)%4+1)):99));
    }
    puts("240 bulk receive cases: PASS");
    return 0;
}
