#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){uint32_t start=UINT32_MAX-5;for(unsigned mask=0;mask<16;++mask)for(uint32_t t=0;t<32;++t){Timer a[4];uint32_t ref=20;for(unsigned i=0;i<4;++i){a[i]=(Timer){(mask&(1U<<i))!=0,start,5U*(i+1U)};if(a[i].active){uint32_t v=t>=a[i].duration?0:a[i].duration-t;if(v<ref)ref=v;}}uint32_t v;assert(wake_delay(a,4,start+t,20,&v)&&v==ref);}puts("512 wake deadline checks across rollover: PASS");}
