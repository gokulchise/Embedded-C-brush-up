#include "module.h"

static int32_t clamp(int32_t v){return v<0?0:v>1000?1000:v;}
bool step(PID *p,uint16_t target,uint16_t measure,uint16_t *out){if(!p||!out||target>1000||measure>1000)return false;int32_t e=(int32_t)target-measure;int32_t d=p->valid?(int32_t)p->prev-measure:0;int32_t next=clamp(p->integral+e);int32_t u=2*e+next+d;if(!((u>1000&&e>0)||(u<0&&e<0)))p->integral=next;*out=(uint16_t)clamp(2*e+p->integral+d);p->prev=measure;p->valid=true;return true;}
