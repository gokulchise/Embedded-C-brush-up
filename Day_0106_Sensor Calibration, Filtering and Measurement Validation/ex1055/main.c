#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){for(unsigned h=0;h<6561;++h){Alarm a={0};unsigned code=h,hi=0,lo=0;bool active=false;for(unsigned i=0;i<8;++i){unsigned x=code%3;code/=3;hi=x==2?hi+1:0;lo=x==0?lo+1:0;if(!active&&hi>=3){active=true;lo=0;}if(active&&lo>=2){active=false;hi=0;}assert(feed(&a,(uint16_t)(x==0?2000:x==1?2750:3500)));assert(a.active==active);}}puts("52488 alarm states: PASS");}
