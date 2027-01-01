#include "module.h"
#include <string.h>

bool scan(Read f,void *ctx,Scan *out){
    if(!f||!out)return false;
    Scan t={0};
    for(unsigned i=0;i<4;++i){if(!f(ctx,i,&t.raw[i])||t.raw[i]>4095)return false;}
    *out=t;return true;
}
