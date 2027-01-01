#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    Context a={0},b={0},cpu={0};
    for(unsigned j=0;j<8;++j) { cpu.r[j]=100+j; b.r[j]=200+j; }
    for(unsigned i=0;i<1000;++i) { assert(exchange(&cpu,&a,&b)); for(unsigned j=0;j<8;++j) assert(cpu.r[j]==200+i+j&&a.r[j]==100+i+j); for(unsigned j=0;j<8;++j)++cpu.r[j]; assert(exchange(&cpu,&b,&a)); for(unsigned j=0;j<8;++j){assert(cpu.r[j]==100+i+j&&b.r[j]==201+i+j); ++cpu.r[j];} }
    assert(!exchange(&cpu,&a,&a)); puts("2000 abstract context switches: PASS");
    return 0;
}
