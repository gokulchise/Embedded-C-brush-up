#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(uint32_t f=0;f<16;++f)for(uint32_t v=0;v<16;++v)for(unsigned a=0;a<2;++a)for(unsigned c=0;c<2;++c){uint32_t t=f;bool ok=a&&c&&v>=f;assert(advance(&t,v,a!=0,c!=0)==ok);assert(t==(ok?v:f));assert(permits(f,v)==(v>=f));}
    puts("1024 floor policy cases: PASS");
    return 0;
}
