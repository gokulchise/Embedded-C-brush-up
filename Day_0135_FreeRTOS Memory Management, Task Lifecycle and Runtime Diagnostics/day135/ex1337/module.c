#include "module.h"
#include "demo.h"

static bool words(size_t bytes, size_t *out)
{
    if (!out || !bytes) return false;
    size_t w=bytes/sizeof(StackType_t)+(bytes%sizeof(StackType_t)!=0);
    if(w>UINT32_MAX) return false;
    *out=w; return true;
}
void run_demo(void)
{
    for(size_t n=1;n<=4096;++n){size_t w=0;CHECK(words(n,&w));CHECK(w*sizeof(StackType_t)>=n);CHECK((w-1)*sizeof(StackType_t)<n);}
    size_t w=99;CHECK(!words(0,&w)&&w==99);
    puts("4096 stack size conversions: PASS");
}
