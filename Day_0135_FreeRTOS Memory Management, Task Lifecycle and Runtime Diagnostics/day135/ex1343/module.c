#include "module.h"
#include "demo.h"

static bool load(uint32_t a,uint32_t b,uint32_t busy,uint16_t *out)
{
    uint32_t dt=b-a;
    if(!out||!dt||busy>dt)return false;
    *out=(uint16_t)(((uint64_t)busy*1000U+dt/2U)/dt);return true;
}
void run_demo(void)
{
    unsigned checks=0;
    for(uint32_t d=1;d<=256;++d)for(uint32_t b=0;b<=d;++b){
        uint16_t v=0;uint32_t a=UINT32_MAX-100;CHECK(load(a,a+d,b,&v));
        CHECK(v==(uint16_t)(1000.0*(double)b/d+0.5));++checks;
    }
    uint16_t v=55;CHECK(!load(0,0,0,&v)&&v==55);printf("%u runtime load calculations: PASS\n",checks);
}
