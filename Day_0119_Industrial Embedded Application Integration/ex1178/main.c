#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned m=0;m<4;++m) for(unsigned c=0;c<5;++c) for(unsigned h=0;h<2;++h) {
        const unsigned masks[4]={9,15,9,25};
        bool ref=(masks[m]&(1U<<c))!=0 && ((c!=2&&c!=4)||h!=0);
        assert(allowed((Mode)m,(Command)c,h!=0)==ref);
    }
    assert(!allowed((Mode)99,READ,true)); puts("40 command admission cases: PASS");
    return 0;
}
