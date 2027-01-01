#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct{Outcome a[3];unsigned i;} Mock;
static Outcome attempt(void *ctx){Mock*m=ctx;assert(m->i<3);return m->a[m->i++];}
int main(void){for(unsigned x=0;x<64;++x)for(unsigned idem=0;idem<2;++idem){Mock m={{(Outcome)(x%4),(Outcome)(x/4%4),(Outcome)(x/16)},0};unsigned n=0;unsigned want=1;while(want<3&&(m.a[want-1]==NO_EFFECT||(idem&&m.a[want-1]==UNCERTAIN)))++want;Outcome r=execute(attempt,&m,idem!=0,&n);assert(n==want&&m.i==want&&r==m.a[want-1]);}puts("128 retry histories: PASS");}
