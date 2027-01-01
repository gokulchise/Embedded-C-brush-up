#include "module.h"

static uint32_t hz(uint32_t clk,uint32_t p,uint32_t n){uint64_t den=(uint64_t)p*n;return (uint32_t)(((uint64_t)clk+den/2)/den);}
bool select_timer(uint32_t clk,uint32_t target,Timer *out){if(!out||!clk||!target||target>clk)return false;uint32_t best=UINT32_MAX;Timer t={0};for(uint32_t p=1;p<=256;++p){uint64_t den=(uint64_t)p*target;uint32_t n=(uint32_t)(clk/den);if(n<1)n=1;if(n>65536)n=65536;for(unsigned k=0;k<2;++k){uint32_t m=n+k;if(m>65536)continue;uint32_t f=hz(clk,p,m),e=f>target?f-target:target-f;if(e<best){best=e;t=(Timer){p-1,m-1,f};}}}*out=t;return true;}
