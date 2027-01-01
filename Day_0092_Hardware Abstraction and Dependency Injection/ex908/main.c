#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {bool pin,fail;} Mock;
static bool write_pin(void *ctx,bool v){Mock *m=ctx;if(m->fail)return false;m->pin=v;return true;}
int main(void) {
for(unsigned polarity=0;polarity<2;polarity++)for(unsigned on=0;on<2;on++){Mock m={0};Pin p={write_pin,&m,polarity!=0};assert(pin_set(&p,on!=0)&&m.pin==(on!=polarity));}
puts("4 polarity cases: PASS");
return 0;
}
