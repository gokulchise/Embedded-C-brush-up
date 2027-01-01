#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    Request r;set_request(&r);assert(consume(&r));assert(!consume(&r));
    for(unsigned i=0;i<32;++i){set_request(&r);r.magic^=UINT32_C(1)<<i;assert(!consume(&r));set_request(&r);r.inverse^=UINT32_C(1)<<i;assert(!consume(&r));}
    puts("64 single-bit request corruptions; one-shot consumption: PASS");
    return 0;
}
