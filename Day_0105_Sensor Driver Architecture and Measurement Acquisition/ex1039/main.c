#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

static bool rd(void *c,uint8_t *v){*v=*(uint8_t*)c;return true;}
static bool wr(void *c,uint8_t v){*(uint8_t*)c=v;return true;}
static bool fail(void *c,uint8_t v){(void)c;(void)v;return false;}
int main(void){
    for(unsigned a=0;a<256;++a) for(unsigned b=0;b<16;++b){
        uint8_t v=(uint8_t)a; assert(configure(rd,wr,&v,15,(uint8_t)b));
        assert(v==((a&240U)|b));
        uint8_t old=v; assert(!configure(rd,fail,&v,15,0)&&v==old);
    }
    puts("4096 register configurations and failed writes: PASS");
}
