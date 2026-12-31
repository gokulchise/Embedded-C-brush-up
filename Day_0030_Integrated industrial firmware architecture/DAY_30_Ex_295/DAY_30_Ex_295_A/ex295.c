/* Exercise 295: Scenario-driven integration verification */
#include "monitor.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    Node n;
    Node_Init(&n);
    assert(!n.relay);
    assert(Node_Sample(&n,2048));
    Node_Command(&n,CMD_START);
    assert(n.relay);
    Node_Poll(&n,250);
    assert(!n.relay && n.control.latched);
    assert(Node_Sample(&n,2048));
    Node_Command(&n,CMD_RESET);
    assert(!n.relay);
    Node_Command(&n,CMD_START);
    assert(n.relay);
    assert(!Node_Sample(&n,4096));
    assert(!n.relay);
    puts("Startup, stale measurement, reset, invalid ADC: PASS");
    
    return 0;
}
