#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned enumerate(unsigned mask,bool seen[256]){unsigned n=0,s=mask;for(;;){assert(!seen[s]);seen[s]=true;++n;if(!s)break;s=(s-1U)&mask;}return n;}
int main(void){unsigned total=0;for(unsigned m=0;m<256;++m){bool seen[256]={0};total+=enumerate(m,seen);for(unsigned s=0;s<256;++s)assert(seen[s]==((s&m)==s));}assert(total==6561);printf("256 masks; %u submasks verified.\n",total);}
