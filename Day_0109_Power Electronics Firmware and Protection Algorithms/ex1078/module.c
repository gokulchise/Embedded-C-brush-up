#include "module.h"

void sample(Bus *b,unsigned v){if(v<=280)b->uv=true;else if(v>=300)b->uv=false;if(v>=420)b->ov=true;else if(v<=400)b->ov=false;}
