/* Exercise 279: Fault severity and deterministic priority selection */
#include "fault.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    assert(priority(15)==2);
    assert(priority(8)==3);
    assert(priority(3)==1);
    assert(priority(0)==-1);
    puts("Severity and equal-priority tie-break: PASS");
    
    return 0;
}
