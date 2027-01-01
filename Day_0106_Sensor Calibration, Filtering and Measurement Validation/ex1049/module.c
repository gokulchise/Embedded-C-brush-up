#include "module.h"
#include <string.h>

static bool valid(const Table *t){if(!t)return false;for(unsigned i=0;i<4;++i){if(t->x[i]>4095||t->y[i]>5000||(i&&(t->x[i]<=t->x[i-1]||t->y[i]<t->y[i-1])))return false;}return true;}
bool configure(Table *out,const Table *t){if(!out||!valid(t))return false;*out=*t;return true;}
bool convert(const Table *t,uint16_t x,uint16_t *out){
    if(!out||!valid(t)||x<t->x[0]||x>t->x[3])return false;
    unsigned i=0;while(i<2&&x>t->x[i+1])++i;
    uint32_t d=(uint32_t)t->x[i+1]-t->x[i];
    uint32_t n=((uint32_t)x-t->x[i])*((uint32_t)t->y[i+1]-t->y[i]);
    *out=(uint16_t)(t->y[i]+(n+d/2U)/d);return true;
}
