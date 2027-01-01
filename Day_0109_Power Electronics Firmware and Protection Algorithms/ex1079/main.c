#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned l=0;l<2;++l)for(unsigned h=0;h<2;++h)for(unsigned i=0;i<=150;++i){Trip t={l!=0};sample(&t,i,h!=0);assert(t.latched==(l||h||i>=100));bool prev=t.latched;bool ok=!h&&i<80;assert(reset(&t,i,h!=0)==ok);assert(t.latched==(!ok&&prev));}puts("604 trip/reset cases: PASS");}
