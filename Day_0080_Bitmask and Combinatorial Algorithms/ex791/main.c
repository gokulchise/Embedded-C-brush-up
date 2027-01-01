#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{W=3};typedef struct{uint32_t w[W];} Bits;
static Bits combine(Bits a,Bits b,unsigned mode){Bits r={0};for(size_t i=0;i<W;++i)r.w[i]=mode==0?a.w[i]&b.w[i]:mode==1?a.w[i]|b.w[i]:a.w[i]&~b.w[i];return r;}
static bool has(Bits b,unsigned i){return (b.w[i/32]&(UINT32_C(1)<<(i%32)))!=0;}
int main(void){Bits a={{0xAAAAAAAAU,0x55555555U,UINT32_MAX}},b={{0x33333333U,0xF0F0F0F0U,0}};for(unsigned mode=0;mode<3;++mode){Bits r=combine(a,b,mode);for(unsigned i=0;i<96;++i){bool x=has(a,i),y=has(b,i);assert(has(r,i)==(mode==0?x&&y:mode==1?x||y:x&&!y));}}puts("288 capability-bit comparisons passed.");}
