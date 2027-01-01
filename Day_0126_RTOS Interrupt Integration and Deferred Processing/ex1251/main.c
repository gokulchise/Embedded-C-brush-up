#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned i=0;i<32;++i)for(unsigned t=0;t<32;++t)assert(allowed(i,t)==(i<=15&&t>=1&&t<=15&&i>=t));
    puts("1024 logical priority pairs: PASS");
    return 0;
}
