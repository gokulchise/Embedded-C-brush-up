#include "module.h"

static int32_t clamp(int32_t v){return v<0?0:v>1000?1000:v;}
bool start(Motor *m,uint16_t target){if(!m||m->state!=STOPPED||target>1000)return false;*m=(Motor){RUNNING,target,0,0};return true;}
void stop(Motor *m){if(m->state!=LOCKED)m->state=STOPPED;m->duty=0;m->integral=0;}
bool reset(Motor *m,bool healthy){if(!m||m->state!=LOCKED||!healthy)return false;*m=(Motor){0};return true;}
uint16_t step(Motor *m,bool valid,uint16_t speed){if(m->state!=RUNNING)return 0;if(!valid||speed>1000){m->state=LOCKED;m->duty=0;m->integral=0;return 0;}int32_t e=(int32_t)m->target-speed;int32_t candidate=clamp(m->integral+e);int32_t u=2*e+candidate;if(!((u>1000&&e>0)||(u<0&&e<0)))m->integral=candidate;m->duty=(uint16_t)clamp(2*e+m->integral);return m->duty;}
