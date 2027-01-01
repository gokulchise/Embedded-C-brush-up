#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void){for(uint32_t i=0;i<65536;++i){uint32_t v=(i<<16)|(65535U-i),out=0;uint8_t a[6]={0,0,0,0,0,0xA5};assert(put_u32(a+1,4,v)&&get_u32(a+1,4,&out)&&out==v&&a[0]==0&&a[5]==0xA5);assert(a[1]==(uint8_t)(v>>24)&&a[4]==(uint8_t)v);}uint8_t a[]={1,2,3,4};uint32_t v=77;assert(!put_u32(a,3,0)&&a[0]==1&&!get_u32(a,3,&v)&&v==77);puts("65536 unaligned codec round-trips; bounds: PASS");}
