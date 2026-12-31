/* Exercise 283: Bounded recovery attempts and exponential backoff */
#include "fault.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    Recovery r={0};
    assert(retry(&r,0));
    assert(!retry(&r,99));
    assert(retry(&r,100));
    assert(!retry(&r,299));
    assert(retry(&r,300));
    assert(retry(&r,700));
    assert(!retry(&r,1500));
    puts("Attempt times: 0, 100, 300, 700 ms; budget: PASS");
    
    return 0;
}
