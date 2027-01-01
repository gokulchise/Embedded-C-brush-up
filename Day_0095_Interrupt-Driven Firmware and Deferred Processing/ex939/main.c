#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned initial=0;initial<2;initial++)for(unsigned n=1;n<=16;n++)
    {
        Irq i=
        {
            initial!=0
        };
        bool a[16];
        for(unsigned j=0;j<n;j++)
        {
            a[j]=enter(&i);
            assert(!i.enabled);
        }
        for(unsigned j=n;j>0;j--)
        {
            leave(&i,a[j-1]);
            assert(i.enabled==(j==1&&initial!=0));
        }
    }
    puts("32 nested-mask configurations: PASS");
}
