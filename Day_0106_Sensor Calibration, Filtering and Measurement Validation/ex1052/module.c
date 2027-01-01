#include "module.h"
#include <string.h>

bool feed(Filter *f,uint16_t x,uint16_t *out){
    if(!f||!out||x>4095)return false;
    int32_t target=(int32_t)x*256;
    if(!f->valid){f->q=target;f->valid=true;}else f->q+=(target-f->q)/4;
    *out=(uint16_t)((f->q+128)/256);return true;
}
