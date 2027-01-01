#include "module.h"
bool init(Bank *b)
{
    if(mtx_init(&b->locks[0],mtx_plain)!=thrd_success)return false;
    if(mtx_init(&b->locks[1],mtx_plain)!=thrd_success)
    {
        mtx_destroy(&b->locks[0]);
        return false;
    }
    b->balance[0]=b->balance[1]=10000;
    return true;
}
void transfer(Bank *b,unsigned from,unsigned amount)
{
    mtx_lock(&b->locks[0]);
    mtx_lock(&b->locks[1]);
    b->balance[from]-=amount;
    b->balance[1U-from]+=amount;
    mtx_unlock(&b->locks[1]);
    mtx_unlock(&b->locks[0]);
}
void destroy(Bank *b)
{
    mtx_destroy(&b->locks[1]);
    mtx_destroy(&b->locks[0]);
}
