#include "module.h"
#include "demo.h"

static bool mode(const unsigned votes[3],unsigned *out){
 unsigned v=2;for(unsigned i=0;i<3;++i){if(votes[i]>2)return false;if(votes[i]<v)v=votes[i];}*out=v;return true;
}

void run_demo(void)
{
unsigned cases=0;for(unsigned a=0;a<4;++a)for(unsigned b=0;b<4;++b)for(unsigned c=0;c<4;++c){unsigned v[3]={a,b,c},out=99;bool ok=a<3&&b<3&&c<3;CHECK(mode(v,&out)==ok);unsigned ref=a<b?a:b;ref=ref<c?ref:c;CHECK(out==(ok?ref:99U));++cases;}printf("%u power vote configurations: PASS\n",cases);
}
