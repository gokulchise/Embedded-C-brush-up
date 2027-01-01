#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned a=0;a<6;a++)for(unsigned q=0;q<6;q++)for(unsigned mask=0;mask<16;mask++)
    {
        uint16_t m[4]=
        {
            9,9,9,9
        } ,v[4];
        for(unsigned i=0;i<4;i++)v[i]=(mask&(1U<<i))?1001:100;
        unsigned r=write_many(m,a,q,v);
        bool ok=a<4&&q&&q<=4-a&&(mask&((1U<<q)-1U))==0;
        assert((r==0)==ok);
        for(unsigned i=0;i<4;i++)assert(m[i]==(ok&&i>=a&&i<a+q?100:9));
    }
    puts("576 batch write cases: PASS");
    return 0;
}
