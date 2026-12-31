/* Exercise 290: Bounded command decoding and typed dispatch */
#include "node.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    Control c={0};
    assert(decode("START",5)==CMD_START);
    assert(decode("STARTX",6)==CMD_UNKNOWN);
    assert(decode("ST",2)==CMD_UNKNOWN);
    command(&c,decode("START",5),true);
    assert(output(&c,true));
    command(&c,decode("STOP",4),true);
    assert(!output(&c,true));
    puts("Exact bounded commands and typed dispatch: PASS");
    
    return 0;
}
