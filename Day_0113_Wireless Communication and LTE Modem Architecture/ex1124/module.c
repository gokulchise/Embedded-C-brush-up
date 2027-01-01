#include "module.h"
#include <string.h>
#include <stdio.h>

uint32_t failed(Retry *r)
{
    unsigned e=r->failures<5?r->failures:5;
    if(r->failures<5) ++r->failures;
    return UINT32_C(1)<<e;
}
void connected(Retry *r){r->failures=0;}
