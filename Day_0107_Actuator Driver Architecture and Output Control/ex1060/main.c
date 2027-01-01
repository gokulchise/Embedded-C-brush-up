#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned a=0;a<=1000;a+=25)for(unsigned b=0;b<=1000;b+=25)for(unsigned d=1;d<=50;d+=7){uint16_t v;assert(slew((uint16_t)a,(uint16_t)b,(uint16_t)d,&v));int expected=(int)a;if(b>a)expected+=(int)d;else if(b<a)expected-=(int)d;if(b>=a&&expected>(int)b)expected=(int)b;if(b<a&&expected<(int)b)expected=(int)b;assert(v==expected);}puts("13448 slew combinations: PASS");}
