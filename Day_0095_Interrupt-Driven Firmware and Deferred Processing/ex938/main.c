#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    Counter c=
    {
        0
    };
    for(unsigned n=0;n<=512;n++)
    {
        for(unsigned i=0;i<n;i++)signal_event(&c);
        assert(drain(&c)==(n<255?n:255));
        assert(drain(&c)==0);
    }
    puts("513 burst sizes; saturation and drain: PASS");
}
