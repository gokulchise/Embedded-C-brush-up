#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(unsigned a=0;a<4;++a) for(unsigned b=0;b<4;++b) for(unsigned c=0;c<4;++c) for(unsigned m=0;m<8;++m) { unsigned p[3]={a,b,c}; int ref=-1; for(unsigned level=0;level<4&&ref<0;++level) for(unsigned i=0;i<3;++i) if((m&(1U<<i))&&p[i]==level){ref=(int)i;break;} assert(choose(m,p)==ref);++cases; }
    printf("%u priority cases: PASS\n",cases);
    return 0;
}
