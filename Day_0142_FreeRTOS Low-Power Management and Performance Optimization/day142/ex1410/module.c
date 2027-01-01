#include "module.h"
#include "demo.h"

typedef struct {uint32_t rem;} Clock;
static uint32_t advance(Clock *c,uint32_t counts){
 uint64_t n=(uint64_t)counts*1000U+c->rem;c->rem=(uint32_t)(n%32768U);return (uint32_t)(n/32768U);
}

void run_demo(void)
{
unsigned cases=0;for(unsigned a=0;a<128;++a)for(unsigned b=0;b<128;++b){Clock x={0},y={0};uint32_t one=advance(&x,a+b);uint32_t two=advance(&y,a);two+=advance(&y,b);CHECK(one==two&&x.rem==y.rem);++cases;}Clock x={0};CHECK(advance(&x,32768)==1000&&x.rem==0);printf("%u fractional clock split cases: PASS\n",cases);
}
