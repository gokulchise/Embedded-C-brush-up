/* Exercise 282: Rollover-safe timed fault qualification */
#include "fault.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    Timed t={0};
    assert(!timed(&t,true,UINT32_MAX-9U,20));
    assert(!timed(&t,true,9,20));
    assert(timed(&t,true,10,20));
    assert(!timed(&t,false,11,20));
    puts("20 ms qualification across rollover: PASS");
    
    return 0;
}
