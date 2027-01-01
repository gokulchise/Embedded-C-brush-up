#include "module.h"

void stop(Supervisor *s){s->running=false;s->duty=0;}
void observe(Supervisor *s,bool valid,unsigned bus,int temp,bool hw){s->healthy=valid&&!hw&&bus>=300&&bus<=400&&temp>= -40&&temp<90;if(!s->healthy){s->locked=true;s->limit=0;stop(s);return;}s->limit=(uint16_t)(temp<=60?1000:(90-temp)*1000/30);if(s->duty>s->limit)s->duty=s->limit;}
bool reset(Supervisor *s){if(!s->healthy||!s->locked)return false;s->locked=false;stop(s);return true;}
bool start(Supervisor *s){if(!s->healthy||s->locked)return false;s->running=true;return true;}
bool command(Supervisor *s,uint16_t request){if(request>1000||!s->running||!s->healthy||s->locked)return false;s->duty=request<s->limit?request:s->limit;return true;}
