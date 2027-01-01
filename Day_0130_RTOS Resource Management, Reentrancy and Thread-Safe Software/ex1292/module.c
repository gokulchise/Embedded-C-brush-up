#include "module.h"
#include <string.h>
bool take(Sem *s)
{
    unsigned n=atomic_load(&s->credits);
    while(n)
    {
        if(atomic_compare_exchange_weak(&s->credits,&n,n-1))return true;
    }
    return false;
}
bool give(Sem *s)
{
    unsigned n=atomic_load(&s->credits);
    while(n<4)
    {
        if(atomic_compare_exchange_weak(&s->credits,&n,n+1))return true;
    }
    return false;
}
