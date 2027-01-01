#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
Request r={1,sizeof r,50}; uint16_t p=10; assert(!apply(2,sizeof r,&r,&p)&&p==10); assert(!apply(1,1,&r,&p)&&p==10); assert(apply(1,sizeof r,&r,&p)&&p==50); r.period=0; assert(!apply(1,sizeof r,&r,&p)&&p==50); puts("Version, size and payload checks: PASS");
return 0;
}
