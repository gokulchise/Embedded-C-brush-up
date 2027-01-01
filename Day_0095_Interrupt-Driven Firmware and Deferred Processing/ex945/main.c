#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned m=0;m<256;m++)for(unsigned b=0;b<=8;b++)
    {
        Work w=
        {
            0
        };
        unsigned h=0;
        post(&w,m);
        assert(run(&w,b,&h)<=b);
        assert((h|w.backlog)==m);
        assert(!(h&w.backlog));
        unsigned h2=0;
        run(&w,8,&h2);
        assert((h|h2)==m&&!w.backlog);
    }
    puts("2304 event-mask/budget cases: PASS");
}
