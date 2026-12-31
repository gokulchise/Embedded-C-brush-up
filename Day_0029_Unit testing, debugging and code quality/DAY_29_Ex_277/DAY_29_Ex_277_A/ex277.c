/* Exercise 277: Active conditions and latched fault history */
#include "fault.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    Fault f={0};
    fault_update(&f,3);
    fault_update(&f,1);
    fault_clear(&f,3);
    assert(f.active==1 && f.latched==1);
    fault_update(&f,0);
    fault_clear(&f,1);
    assert(!f.latched);
    puts("Active faults cannot be cleared; history clear: PASS");
    
    return 0;
}
