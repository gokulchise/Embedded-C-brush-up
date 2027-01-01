#include "module.h"
#include "demo.h"

typedef struct {bool alarm;unsigned count;} Alarm;
static void step(Alarm *a,uint16_t raw)
{
    bool qualifies=a->alarm?raw<=2000:raw>=3000;
    if(!qualifies){a->count=0;return;}
    if(++a->count==(a->alarm?2U:3U)){a->alarm=!a->alarm;a->count=0;}
}
void run_demo(void){unsigned n=0;for(unsigned h=0;h<6561;++h){Alarm a={0};unsigned x=h,hi=0,lo=0;bool ref=false;for(unsigned j=0;j<8;++j){unsigned op=x%3;x/=3;uint16_t v=(uint16_t)(op==0?1000:op==1?2500:3500);hi=op==2?hi+1:0;lo=op==0?lo+1:0;if(!ref&&hi==3){ref=true;hi=0;}if(ref&&lo==2){ref=false;lo=0;}step(&a,v);CHECK(a.alarm==ref);++n;}}printf("%u alarm state checks: PASS\n",n);}
