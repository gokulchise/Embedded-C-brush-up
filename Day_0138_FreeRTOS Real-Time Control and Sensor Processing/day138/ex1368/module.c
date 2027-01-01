#include "module.h"
#include "demo.h"

static bool convert(uint16_t raw,unsigned gain,int offset,uint16_t *out)
{
    if(!out||raw>4095||gain>2000||offset < -1000||offset>1000)return false;
    int64_t v=((int64_t)raw*3300*gain+2047500)/4095000+offset;
    *out=(uint16_t)(v<0?0:v>3300?3300:v);return true;
}
void run_demo(void){unsigned n=0;for(unsigned r=0;r<4096;++r)for(unsigned g=0;g<=2000;g+=500)for(int o=-1000;o<=1000;o+=500){uint16_t v;CHECK(convert((uint16_t)r,g,o,&v));int64_t ref=((int64_t)r*3300*g+2047500)/4095000+o;CHECK(v==(ref<0?0:ref>3300?3300:ref));++n;}printf("%u calibrated conversions: PASS\n",n);}
