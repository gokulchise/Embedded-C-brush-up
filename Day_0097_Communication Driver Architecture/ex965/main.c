#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void){for(unsigned n=0;n<4;++n)for(unsigned m=0;m<16;++m){Arb a={n};unsigned v=99;bool ok=choose(&a,m,&v);assert(ok==(m!=0));if(ok){assert(m&(1U<<v));for(unsigned k=0;k<(v+4-n)%4;++k)assert(!(m&(1U<<((n+k)%4))));assert(a.next==(v+1)%4);}else assert(v==99&&a.next==n);}Arb a={0};unsigned v;for(unsigned i=0;i<1000;++i){assert(choose(&a,15,&v)&&v==i%4);}puts("64 arbitration cases; 1000 fair selections: PASS");}
