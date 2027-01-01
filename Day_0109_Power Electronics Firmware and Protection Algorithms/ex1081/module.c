#include "module.h"

bool start(Precharge *p,uint32_t now){if(!p||p->state!=IDLE)return false;*p=(Precharge){WAIT,now,0};return true;}
State step(Precharge *p,uint32_t now,bool valid,unsigned percent){if(p->state!=WAIT)return p->state;if(!valid||percent>100||now-p->stamp>=10U)p->state=FAULT;else if(percent<90)p->count=0;else if(++p->count==2)p->state=READY;return p->state;}
void reset(Precharge *p){*p=(Precharge){0};}
