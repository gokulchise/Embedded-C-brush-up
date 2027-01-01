#include "module.h"

bool change(Clock *c,Mode want,Apply apply,void *ctx){if(!c||!apply||c->leases||c->mode==UNKNOWN||(want!=LOW&&want!=HIGH))return false;if(want==c->mode)return true;Result r=apply(ctx,want);if(r==APPLIED){c->mode=want;return true;}if(r!=REJECTED)c->mode=UNKNOWN;return false;}
