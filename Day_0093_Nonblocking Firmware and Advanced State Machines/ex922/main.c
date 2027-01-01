#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for (unsigned k=0;k<2;++k) {
        Drive d={0}; Direction a=k?REV:FWD,b=k?FWD:REV; uint32_t t=UINT32_MAX-1U;
        request(&d,a,t); step(&d,t); assert(d.actual==a);
        request(&d,b,t); assert(d.actual==OFF);
        step(&d,t+2U); assert(d.actual==OFF); step(&d,t+3U); assert(d.actual==b);
        request(&d,OFF,t+4U); request(&d,a,t+4U); step(&d,t+6U); assert(d.actual==OFF);
        step(&d,t+7U); assert(d.actual==a);
    }
    puts("Both direction transitions; stop/restart dead time: PASS");
    return 0;
}
