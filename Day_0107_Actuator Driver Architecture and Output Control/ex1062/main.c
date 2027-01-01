#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned h=0;h<256;++h){Feedback s={0};bool latched=false;for(unsigned i=0;i<8;++i){bool mismatch=((h>>i)&1U)!=0;if(i>=2&&((h>>(i-2))&7U)==7U)latched=true;assert(sample(&s,true,!mismatch)==latched);}assert(!reset(&s,true,false));assert(reset(&s,true,true)&&!s.fault);}puts("2048 feedback samples; latch reset: PASS");}
