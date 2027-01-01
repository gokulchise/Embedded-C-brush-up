#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void)
{
    for(unsigned t=0;t<8;++t)for(unsigned j=0;j<8;++j){
        Port p={0};uint32_t base=UINT32_MAX-j;
        assert(start(&p,base) && p.de && !start(&p,base));
        for(unsigned i=0;i<=7;++i){
            State r=step(&p,base+i,i>=t);
            State want=t>=5?(i<5?SEND:FAULT):(i<t?SEND:i<t+2?HOLD:IDLE);
            assert(r==want && p.de==(want==SEND||want==HOLD));
        }
    }
    puts("64 RS485 completion/rollover scenarios: PASS");
}
