#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(unsigned a=0;a<8;++a) for(unsigned b=0;b<8;++b) for(unsigned c=0;c<8;++c) for(unsigned id=0;id<3;++id) for(unsigned v=0;v<8;++v) { unsigned base[]={a,b,c}; Priority p; assert(init(&p,base)); bool ok=v<=base[id]; assert(boost(&p,id,v)==ok); unsigned effective[]={a,b,c}; if(ok) effective[id]=v; for(unsigned m=0;m<8;++m) { int ref=-1; for(unsigned j=0;j<8&&ref<0;++j) for(unsigned i=0;i<3;++i) if((m&(1U<<i))&&effective[i]==j){ref=(int)i;break;} assert(choose(&p,m)==ref);++cases; } assert(clear(&p,id)&&p.effective[id]==base[id]); }
    printf("%u effective priority selections: PASS\n",cases);
    return 0;
}
