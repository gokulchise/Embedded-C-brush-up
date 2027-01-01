#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
Counter a={0},b={0}; for(unsigned i=0;i<70000;i++) counter_inc(&a); counter_inc(&b); assert(a.value==UINT16_MAX && b.value==1); counter_reset(&a); assert(a.value==0 && b.value==1); puts("70000 increments; instance isolation: PASS");
return 0;
}
