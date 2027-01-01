#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

typedef struct{unsigned n,ok;} Mock;
static bool rd(void *c,uint16_t *v){Mock*m=c;*v=123;return ++m->n==m->ok;}
int main(void){for(unsigned k=1;k<=4;++k){Retry r={0,PENDING,99};Mock m={0,k};for(unsigned i=0;i<8;++i)step(&r,rd,&m);assert(r.state==(k<=3?DONE:FAILED));assert(m.n==(k<=3?k:3));assert(r.raw==(k<=3?123:99));}puts("4 retry schedules; terminal states: PASS");}
