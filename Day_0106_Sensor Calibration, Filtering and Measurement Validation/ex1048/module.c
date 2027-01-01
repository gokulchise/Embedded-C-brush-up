#include "module.h"
#include <string.h>

static bool valid(Cal c){return c.x0<c.x1&&c.x1<=4095&&c.y0<c.y1&&c.y1<=5000;}
bool configure(Cal *out,Cal c){if(!out||!valid(c))return false;*out=c;return true;}
bool convert(const Cal *c,uint16_t x,uint16_t *out){
    if(!c||!out||!valid(*c)||x<c->x0||x>c->x1)return false;
    uint32_t den=(uint32_t)c->x1-c->x0;
    uint32_t num=((uint32_t)x-c->x0)*((uint32_t)c->y1-c->y0);
    *out=(uint16_t)(c->y0+(num+den/2U)/den);return true;
}
