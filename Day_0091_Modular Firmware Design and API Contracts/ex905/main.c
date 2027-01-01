#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
Config c={10,0}; assert(update(&c,0,20)); assert(!update(&c,0,30)&&c.period==20&&c.rev==1); assert(!update(&c,1,0)); c.rev=UINT32_MAX; assert(!update(&c,UINT32_MAX,1)); puts("Stale writer and revision exhaustion: PASS");
return 0;
}
