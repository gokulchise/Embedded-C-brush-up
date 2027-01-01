#include "module.h"
#include <string.h>

static int32_t signed16(const uint8_t *p){
    uint32_t v=((uint32_t)p[0]<<8)|p[1]; return (int32_t)v-(v>=32768?65536:0);
}
bool acquire(Burst f,void *ctx,Axes *out){
    uint8_t a[6]; if(!f||!out||f(ctx,a,6)!=6)return false;
    *out=(Axes){signed16(a),signed16(a+2),signed16(a+4)}; return true;
}
