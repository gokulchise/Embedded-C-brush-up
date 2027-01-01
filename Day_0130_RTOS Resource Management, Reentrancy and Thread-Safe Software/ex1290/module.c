#include "module.h"
#include <string.h>
Result try_acquire(mtx_t *m)
{
    if(!m)return ERROR;
    int r=mtx_trylock(m);
    return r==thrd_success?ACQUIRED:r==thrd_busy?BUSY:ERROR;
}
