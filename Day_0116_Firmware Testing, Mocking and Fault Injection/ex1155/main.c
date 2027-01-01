#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(uint32_t dt=0;dt<64;++dt) for(unsigned done=0;done<2;++done) {
        Monitor m={0}; uint32_t start=UINT32_MAX-2U;
        assert(request(&m,start)); assert(!request(&m,start));
        State expected=dt>=5?VIOLATION:done?DONE:WAIT;
        assert(observe(&m,start+dt,done!=0)==expected);
        if(expected==VIOLATION) assert(observe(&m,start+dt,true)==VIOLATION && !request(&m,start+dt));
    }
    puts("128 temporal response cases; rollover: PASS");
    return 0;
}
