#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned m=0;m<16;++m) for(unsigned start=0;start<4;++start) {
        Work w={0,start}; for(unsigned i=0;i<4;++i) if(m&(1U<<i)) { assert(post(&w,i)); assert(post(&w,i)); }
        for(unsigned k=0;k<4;++k) { unsigned i=(start+k)%4U,id=9; if(m&(1U<<i)) assert(claim(&w,&id)&&id==i); }
        unsigned id=9; assert(!claim(&w,&id)&&id==9);
    }
    puts("64 coalesced work configurations: PASS");
    return 0;
}
