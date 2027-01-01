#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){unsigned seq[]={0,1,3,2};for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j){int d=99;bool ok=decode(seq[i],seq[j],&d);unsigned gap=(j+4-i)%4;assert(ok==(gap!=2));assert(d==(gap==0?0:gap==1?1:gap==3?-1:99));}puts("16 quadrature transitions: PASS");}
