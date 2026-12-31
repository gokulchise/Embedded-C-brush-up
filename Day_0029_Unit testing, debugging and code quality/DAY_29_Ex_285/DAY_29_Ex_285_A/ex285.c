/* Exercise 285: Windowed task-health voting for watchdog supervision */
#include "fault.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    Health h={0};
    h.votes=3;
    assert(!vote_poll(&h,99,100,3));
    assert(vote_poll(&h,100,100,3));
    h.votes=1;
    assert(!vote_poll(&h,200,100,3));
    h.votes=3;
    assert(!vote_poll(&h,400,100,3));
    puts("Complete votes, missing votes, missed window: PASS");
    
    return 0;
}
