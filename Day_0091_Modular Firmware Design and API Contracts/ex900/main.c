#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
unsigned n=0; for(unsigned l=0;l<8;l++) for(unsigned h=0;h<8;h++) for(unsigned p=0;p<3;p++){Config d={1,2,5}, c={(uint16_t)l,(uint16_t)h,(uint16_t)p}; bool ok=l<h&&p; assert(config_commit(&d,&c)==ok); assert(d.low==(ok?l:1U)&&d.high==(ok?h:2U)&&d.period==(ok?p:5U)); ++n;} printf("%u configurations: PASS\n",n);
return 0;
}
