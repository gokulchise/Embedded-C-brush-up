#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static bool reserve(uint8_t *map,unsigned n,unsigned *out){if(!map||!out||!n||n>8)return false;for(unsigned i=0;i<=8U-n;++i){uint8_t mask=(uint8_t)(((1U<<n)-1U)<<i);if(!(*map&mask)){*map|=mask;*out=i;return true;}}return false;}
int main(void){uint8_t map=0x55;unsigned total=0,run=0,largest=0;for(unsigned i=0;i<8;++i){if(!(map&(1U<<i))){++total;++run;if(run>largest)largest=run;}else run=0;}unsigned pos=99;assert(total==4&&largest==1);assert(!reserve(&map,2,&pos)&&map==0x55&&pos==99);assert(reserve(&map,1,&pos)&&pos==1);printf("Free blocks=%u Largest run=%u; fragmentation: PASS\n",total,largest);}

