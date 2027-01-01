#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
for (unsigned i=0;i<4096;i++) { uint16_t v=0; assert(convert((uint16_t)i,&v)==OK); assert(v==i*3300U/4095U); }
uint16_t v=99; assert(convert(4096,&v)==RANGE && v==99); assert(convert(0,NULL)==INVALID); puts("4096 conversions; rollback: PASS");
return 0;
}
