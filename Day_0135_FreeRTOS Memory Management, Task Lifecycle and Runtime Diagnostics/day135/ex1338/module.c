#include "module.h"
#include "demo.h"

static bool budget(const uint32_t w[3],size_t cap,size_t *out)
{
    if(!w||!out)return false;
    size_t used=0;
    for(unsigned i=0;i<3;++i){
        if(!w[i]||w[i]>(cap-used)/sizeof(StackType_t))return false;
        used+=(size_t)w[i]*sizeof(StackType_t);
        if(sizeof(StaticTask_t)>cap-used)return false;
        used+=sizeof(StaticTask_t);
    }
    *out=used;return true;
}
void run_demo(void)
{
    unsigned checks=0;
    for(uint32_t a=1;a<=8;++a)for(uint32_t b=1;b<=8;++b)for(uint32_t c=1;c<=8;++c){
        uint32_t w[]={a,b,c};size_t need=(a+b+c)*sizeof(StackType_t)+3*sizeof(StaticTask_t);
        size_t got=999;CHECK(!budget(w,need-1,&got)&&got==999);CHECK(budget(w,need,&got)&&got==need);checks+=2;
    }
    printf("%u static memory budget boundaries: PASS\n",checks);
}
