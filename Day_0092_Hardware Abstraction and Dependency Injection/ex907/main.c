#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {bool pin,fail;} Mock;
static bool write_pin(void *ctx,bool v){Mock *m=ctx;if(m->fail)return false;m->pin=v;return true;}
int main(void) {
Mock m={0};Output o={write_pin,&m,false};assert(output_set(&o,true)&&m.pin&&o.on);m.fail=true;assert(!output_set(&o,false)&&o.on&&m.pin);puts("GPIO success and failure rollback: PASS");
return 0;
}
