#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    unsigned cases=0;for(unsigned m=0;m<16;++m)for(uint32_t a=0;a<8;++a)for(uint32_t b=0;b<8;++b)for(uint32_t f=0;f<8;++f){Slot s[2]={{(m&1U)!=0,(m&2U)!=0,a},{(m&4U)!=0,(m&8U)!=0,b}};bool x=(m&3U)==3U && a>=f,y=(m&12U)==12U && b>=f;int ref=x&&(!y||a>=b)?0:y?1:-1;assert(select_slot(s,f)==ref);++cases;}
    printf("%u slot selection cases: PASS\n",cases);
    return 0;
}
