#include "module.h"

void sample(Trip *t,unsigned current,bool hw){t->latched=t->latched||hw||current>=100;}
bool reset(Trip *t,unsigned current,bool hw){if(hw||current>=80)return false;t->latched=false;return true;}
