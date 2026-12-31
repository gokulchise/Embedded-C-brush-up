/* Exercise 281: Saturating diagnostic counters and edge counting */
#include "fault.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    Edges e={0};
    edge(&e,true);
    edge(&e,true);
    edge(&e,false);
    edge(&e,true);
    assert(e.count==2);
    e.count=UINT32_MAX;
    edge(&e,false);
    edge(&e,true);
    assert(e.count==UINT32_MAX);
    puts("Rising edges=2; saturation: PASS");
    
    return 0;
}
