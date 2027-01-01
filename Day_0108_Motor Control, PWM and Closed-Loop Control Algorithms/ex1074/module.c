#include "module.h"

static int32_t clamp(int32_t v){return v<0?0:v>1000?1000:v;}
bool step(PI *p,int32_t error,uint16_t *out){if(!p||!out||error< -1000||error>1000||p->kp>10||p->ki>10||p->integral<0||p->integral>1000)return false;int32_t prop=error*p->kp;int32_t next=clamp(p->integral+error*p->ki);int32_t u=prop+next;if(!((u>1000&&error>0)||(u<0&&error<0)))p->integral=next;*out=(uint16_t)clamp(prop+p->integral);return true;}
