#include "module.h"
#include <string.h>

void append(Log *l,unsigned id)
{
    if(l->n==CAP){l->a[l->head]=id;l->head=(l->head+1U)%CAP;if(l->lost<UINT32_MAX)++l->lost;}
    else {l->a[(l->head+l->n)%CAP]=id;++l->n;}
}
bool read_log(const Log *l,unsigned i,unsigned *out)
{
    if(!out||i>=l->n)return false;
    *out=l->a[(l->head+i)%CAP];return true;
}
