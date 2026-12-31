/* Exercise 291: Explicit restart policy and output permission */
#include "node.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    Control c={0};
    command(&c,CMD_START,true);
    assert(output(&c,true));
    assert(!output(&c,false));
    assert(!output(&c,true));
    command(&c,CMD_START,true);
    assert(!output(&c,true));
    command(&c,CMD_RESET,true);
    assert(!output(&c,true));
    command(&c,CMD_START,true);
    assert(output(&c,true));
    puts("Trip, no automatic restart, reset then START: PASS");
    
    return 0;
}
