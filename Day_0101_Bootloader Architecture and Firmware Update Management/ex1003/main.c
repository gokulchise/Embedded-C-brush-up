#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    Session s={0};uint32_t old=0;
    for(unsigned i=0;i<1000;++i){uint32_t t;assert(open_session(&s,&t));assert(!accepts(&s,old));assert(!cancel(&s,old));assert(accepts(&s,t));assert(cancel(&s,t));old=t;}
    s.token=UINT32_MAX;assert(!open_session(&s,&old));
    puts("1000 session changes; exhaustion rejection: PASS");
    return 0;
}
