#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

static bool rd(void *c,uint16_t *v){*v=*(uint16_t*)c;return *v!=65535;}
int main(void){
    unsigned calls=0;
    for(unsigned i=0;i<4098;++i) for(unsigned r=0;r<2;++r){
        uint16_t v=(uint16_t)i; Cache c={77,true};
        Status s=acquire(&c,r!=0,rd,&v);
        assert(s==(!r?IDLE:i<=4095?OK:ERROR));
        assert(c.raw==(r&&i<=4095?i:77));++calls;
    }
    puts("8196 readiness/range cases: PASS"); assert(calls==8196);
}
