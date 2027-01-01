#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "device.h"
int main(void){Device a,b; Device_Init(&a); Device_Init(&b); assert(Device_SetInterval(&a,200)); assert(!Device_SetInterval(&a,0)); assert(Device_Sample(&a,365)); assert(Device_Sample(&b,-20)); assert(a.interval==200U && b.interval==100U && a.last==365 && b.last==-20); Device_Init(&a); assert(a.interval==100U && !a.valid && b.valid && b.last==-20); puts("A reset; B unchanged; immutable defaults and isolation: PASS");}

