#include "module.h"

bool step(Guard *g,bool request,uint32_t now){if(g->on&&now-g->stamp>=10U){g->locked=true;g->on=false;}if(g->locked||!request){g->on=false;return false;}if(!g->on){g->stamp=now;g->on=true;}return true;}
bool reset(Guard *g,bool request){if(request||g->on)return false;g->locked=false;return true;}
