#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {Dispatcher *d;unsigned value;} Ctx;
static void receive(void *ctx,unsigned v){Ctx *c=ctx;c->value=v;assert(!emit(c->d,0));assert(!bind(c->d,NULL,NULL));}
int main(void) {
Dispatcher d={0}; assert(!emit(&d,3)); Ctx c={&d,0}; assert(bind(&d,receive,&c)); assert(emit(&d,9)&&c.value==9&&!d.busy); assert(bind(&d,NULL,NULL)&&!emit(&d,1)); puts("Callback delivery and reentry rejection: PASS");
return 0;
}
