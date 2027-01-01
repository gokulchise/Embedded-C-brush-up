#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned a=0;a<9;++a)for(unsigned b=0;b<9;++b)for(unsigned c=0;c<9;++c)for(unsigned k=0;k<3;++k)for(unsigned cap=0;cap<8;++cap)
    {
        Service s=
        {
            {
                a,b,c
            },k
        };
        unsigned budget=cap,ref[3]=
        {
            a,b,c
        },cursor=k;
        for(unsigned j=0;j<cap+1;++j)
        {
            int expected=-1;
            if(j<cap)for(unsigned i=0;i<3;++i)
            {
                if(ref[cursor])
                {
                    expected=(int)cursor;
                    --ref[cursor];
                    cursor=(cursor+1)%3;
                    break;
                }
                cursor=(cursor+1)%3;
            }
            assert(next(&s,&budget)==expected);
            if(expected<0)break;
        }
        assert(!memcmp(s.pending,ref,sizeof ref));
    }
    puts("17496 callback budget configurations: PASS");
    return 0;
}
