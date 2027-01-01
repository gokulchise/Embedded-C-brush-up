#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<625;++h)
    {
        int p[4];
        unsigned v=h;
        bool reach[4][4]=
        {
            {
                false
            }
        };
        for(unsigned i=0;i<4;++i)
        {
            p[i]=(int)(v%5)-1;
            v/=5;
            if(p[i]>=0)reach[i][(unsigned)p[i]]=true;
        }
        for(unsigned k=0;k<4;++k)for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j)reach[i][j]=reach[i][j]||(reach[i][k]&&reach[k][j]);
        bool cycle=false;
        for(unsigned i=0;i<4;++i)cycle=cycle||reach[i][i];
        assert(detect(p)==(cycle?CYCLE:ACYCLIC));
    }
    puts("625 wait-for graphs: PASS");
    return 0;
}
