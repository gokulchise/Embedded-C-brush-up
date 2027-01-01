#include "module.h"
#include <string.h>
bool use_pair(Resources *r,unsigned a,unsigned b)
{
    if(!r||a>=2||b>=2||a==b)return false;
    unsigned lo=a<b?a:b,hi=a<b?b:a;
    if(mtx_lock(&r->locks[lo])!=thrd_success)return false;
    if(mtx_lock(&r->locks[hi])!=thrd_success)
    {
        (void)mtx_unlock(&r->locks[lo]);
        return false;
    }
    ++r->count;
    int x=mtx_unlock(&r->locks[hi]);
    int y=mtx_unlock(&r->locks[lo]);
    return x==thrd_success&&y==thrd_success;
}
