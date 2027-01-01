#include "module.h"

bool command(Actuator *a,uint16_t target){if(!a||target>1000)return false;a->target=target;return true;}
bool start(Actuator *a){if(!a||a->fault||a->locked)return false;a->running=true;return true;}
void stop(Actuator *a){a->running=false;a->duty=0;}
void fault(Actuator *a,bool active){a->fault=active;if(active){a->locked=true;stop(a);}}
bool reset(Actuator *a){if(!a||a->fault)return false;a->locked=false;return true;}
uint16_t step(Actuator *a){if(!a->running||a->fault||a->locked){a->duty=0;return 0;}if(a->duty<a->target){unsigned d=a->target-a->duty;a->duty=(uint16_t)(a->duty+(d>100?100:d));}else{unsigned d=a->duty-a->target;a->duty=(uint16_t)(a->duty-(d>100?100:d));}return a->duty;}
