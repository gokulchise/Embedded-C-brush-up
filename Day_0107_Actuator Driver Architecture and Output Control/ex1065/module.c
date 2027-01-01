#include "module.h"

void fault(Act *a,bool on){a->fault=on;if(on){a->locked=true;a->run=false;}}
bool reset(Act *a){if(a->fault)return false;a->locked=false;return true;}
bool start(Act *a){if(a->fault||a->locked)return false;a->run=true;return true;}
void stop(Act *a){a->run=false;}
