#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<6561;++h)
    {
        Box b=
        {
            0
        };
        int value=-1;
        bool closed=false;
        unsigned code=h;
        for(unsigned j=0;j<8;++j)
        {
            unsigned op=code%3;
            code/=3;
            if(op==0)
            {
                bool ok=!closed&&value<0;
                assert(send(&b,(uint16_t)j)==ok);
                if(ok)value=(int)j;
            }
            else if(op==1)
            {
                close_box(&b);
                closed=true;
            }
            else
            {
                uint16_t out=999;
                Result r=value>=0?DATA:closed?CLOSED:EMPTY;
                assert(receive(&b,&out)==r);
                assert(out==(value>=0?(uint16_t)value:999U));
                value=-1;
            }
            assert(b.full==(value>=0)&&b.closed==closed);
        }
    }
    puts("52488 close/drain states: PASS");
    return 0;
}
