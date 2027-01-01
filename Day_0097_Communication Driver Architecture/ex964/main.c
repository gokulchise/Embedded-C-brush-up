#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void){unsigned cases=0;Window w={0x20000000U,32};for(unsigned off=0;off<40;++off)for(unsigned count=0;count<40;++count)for(unsigned width=0;width<6;++width){Desc d={w.base+off,count,width};bool expect=(width==1||width==2||width==4)&&count>0&&off%width==0&&off+count*width<=32;assert(valid(w,d)==expect);++cases;}assert(!valid((Window){UINT32_MAX,2},(Desc){UINT32_MAX,1,1}));assert(valid((Window){UINT32_MAX,1},(Desc){UINT32_MAX,1,1}));printf("%u DMA descriptor combinations; address limit: PASS\n",cases);}
