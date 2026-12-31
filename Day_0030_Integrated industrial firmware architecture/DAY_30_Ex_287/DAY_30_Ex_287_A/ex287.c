/* Exercise 287: Validated configuration and transactional commit */
#include "node.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    Config c={100,250,800};
    assert(!configure(&c,(Config){0,250,800}));
    assert(c.period==100);
    assert(configure(&c,(Config){200,400,750}));
    assert(c.period==200);
    puts("Invalid config preserved; valid config committed: PASS");
    
    return 0;
}
