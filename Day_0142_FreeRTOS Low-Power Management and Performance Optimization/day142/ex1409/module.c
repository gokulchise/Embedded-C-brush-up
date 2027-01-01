#include "module.h"
#include "demo.h"

static uint32_t plan(uint32_t idle,uint32_t external,uint32_t max,uint32_t guard){
 uint32_t n=idle<external?idle:external;n=n<max?n:max;return n>guard?n-guard:0;
}

void run_demo(void)
{
unsigned cases=0;for(unsigned a=0;a<16;++a)for(unsigned b=0;b<16;++b)for(unsigned c=0;c<16;++c)for(unsigned g=0;g<8;++g){
 unsigned ref=0;for(unsigned n=1;n<=16;++n)if(n+g<=a&&n+g<=b&&n+g<=c)ref=n;
 CHECK(plan(a,b,c,g)==ref);++cases;}printf("%u sleep duration decisions: PASS\n",cases);
}
