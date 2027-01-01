#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(uint32_t p=0;p<256;++p){Energy e={0};uint64_t exact=0;for(uint32_t dt=0;dt<64;++dt){assert(add(&e,p,dt));exact+=(uint64_t)p*dt;assert(e.uj==exact/1000&&e.rem==exact%1000);}}Energy e={UINT64_MAX,999};assert(!add(&e,1,1)&&e.uj==UINT64_MAX&&e.rem==999);puts("16384 energy updates; overflow rollback: PASS");}
