#include "module.h"

bool sample(Feedback *s,bool command,bool actual){if(command==actual)s->count=0;else if(s->count<3)++s->count;if(s->count==3)s->fault=true;return s->fault;}
bool reset(Feedback *s,bool command,bool actual){if(command!=actual)return false;*s=(Feedback){0};return true;}
