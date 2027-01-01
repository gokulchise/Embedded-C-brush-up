#include "module.h"
#include "demo.h"

typedef struct {uint32_t tick;uint8_t task,event,arg;} Event;
static bool encode(Event e,uint8_t b[7]){
 if(e.task>3||!e.event||e.event>4)return false;
 for(unsigned i=0;i<4;++i)b[i]=(uint8_t)(e.tick>>(24-8*i));
 b[4]=e.task;b[5]=e.event;b[6]=e.arg;return true;
}
static bool decode(const uint8_t b[7],Event *e){
 if(b[4]>3||!b[5]||b[5]>4)return false;
 uint32_t t=0;for(unsigned i=0;i<4;++i)t=(t<<8)|b[i];
 *e=(Event){t,b[4],b[5],b[6]};return true;
}

void run_demo(void)
{
unsigned count=0;
for(unsigned t=0;t<4;++t)for(unsigned e=1;e<=4;++e)for(unsigned a=0;a<256;++a){Event x={UINT32_MAX-a,(uint8_t)t,(uint8_t)e,(uint8_t)a},y={0};uint8_t b[7];CHECK(encode(x,b)&&decode(b,&y));CHECK(x.tick==y.tick&&x.task==y.task&&x.event==y.event&&x.arg==y.arg);++count;}
uint8_t b[7]={0,0,0,0,4,1,0};Event x={123,0,1,0};CHECK(!decode(b,&x)&&x.tick==123);CHECK(!encode((Event){0,0,0,0},b)&&b[4]==4);printf("%u trace round trips: PASS\n",count);
}
