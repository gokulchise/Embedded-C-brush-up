#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
Snapshot s={0},a={0}; assert(!snapshot(&s,&a)); assert(publish(&s,100)&&snapshot(&s,&a)); assert(publish(&s,200)); assert(a.raw==100&&a.revision==1&&s.revision==2); s.revision=UINT32_MAX; assert(!publish(&s,300)&&s.raw==200); puts("Snapshot isolation and revision exhaustion: PASS");
return 0;
}
