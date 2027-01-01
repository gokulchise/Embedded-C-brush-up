#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
Meter *a=meter_acquire(),*b=meter_acquire(); assert(a&&b&&a!=b&&!meter_acquire()); assert(meter_add(a,UINT_MAX)); assert(!meter_add(a,1)); assert(meter_value(a)==UINT_MAX && meter_value(b)==0); meter_release(a); Meter *c=meter_acquire(); assert(c&&meter_value(c)==0); meter_release(c); meter_release(b); puts("Pool exhaustion, reuse, overflow: PASS");
return 0;
}
