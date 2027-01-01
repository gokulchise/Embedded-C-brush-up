#include "module.h"

bool begin(Tx *t, uint32_t *token)
{
    if (!token || t->busy || t->token==UINT32_MAX) return false;
    ++t->token; t->busy=true; t->valid=false; *token=t->token; return true;
}
bool finish(Tx *t, uint32_t token, uint16_t value)
{
    if (!t->busy || token!=t->token || value>4095) return false;
    t->value=value; t->valid=true; t->busy=false; return true;
}
void cancel(Tx *t) { t->busy=false; t->valid=false; }
