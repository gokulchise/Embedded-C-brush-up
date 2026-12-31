/* Exercise 294: Budgeted cooperative event scheduling */
#include "node.h"
#include <assert.h>
#include <stdio.h>

static void handle(void *ctx) { ++*(unsigned *)ctx; }

int main(void)
{
    Events e = {7};
    unsigned handled = 0;
    assert(run(&e, 0, handle, &handled) == 0 && e.pending == 7);
    assert(run(&e, 3, handle, &handled) == 3 && e.pending == 4);
    assert(run(&e, 3, handle, &handled) == 3 && e.pending == 1);
    assert(run(&e, 3, handle, &handled) == 1 && e.pending == 0);
    assert(handled == 7);
    puts("7 events drained with budget 3: 3, 3, 1: PASS");
    return 0;
}
