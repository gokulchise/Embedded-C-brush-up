#include "module.h"
#include <string.h>

bool feed(Filter *f,uint16_t x,uint16_t *out){
    if(!f||!out||x>4095)return false;
    if(f->n==4)f->sum-=f->a[f->head];else ++f->n;
    f->a[f->head]=x;f->head=(f->head+1U)%4U;f->sum+=x;
    *out=(uint16_t)((f->sum+f->n/2U)/f->n);return true;
}
