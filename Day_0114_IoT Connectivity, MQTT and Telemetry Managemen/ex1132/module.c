#include "module.h"
#include <string.h>
#include <stdio.h>

Result feed(Parser *p,uint8_t b)
{
    if(p->failed)return CLOSE;
    p->data[p->n++]=b;
    if(p->n==2){if(b>32){p->failed=true;return CLOSE;}p->target=2U+b;}
    if(p->n>=2&&p->n==p->target){p->n=0;p->target=0;return PACKET;}
    return MORE;
}
