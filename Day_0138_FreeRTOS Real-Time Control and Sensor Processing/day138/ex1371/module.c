#include "module.h"
#include "demo.h"

typedef struct {int32_t q;bool valid;} Filter;
static bool step(Filter *f,uint16_t raw,uint16_t *out)
{
    if(!out||raw>4095)return false;
    int32_t target=(int32_t)raw*256;
    if(!f->valid){f->q=target;f->valid=true;}else f->q+=(target-f->q)/4;
    *out=(uint16_t)(f->q/256);return true;
}
void run_demo(void){unsigned n=0;for(unsigned a=0;a<4096;a+=64)for(unsigned b=0;b<4096;b+=64){Filter f={0};uint16_t o;CHECK(step(&f,(uint16_t)a,&o)&&o==a);for(unsigned j=0;j<16;++j){int32_t old=f.q;CHECK(step(&f,(uint16_t)b,&o));int32_t target=(int32_t)b*256;CHECK(f.q==old+(target-old)/4);CHECK(f.q>=0&&f.q<=4095*256);++n;}}printf("%u low-pass updates: PASS\n",n);}
