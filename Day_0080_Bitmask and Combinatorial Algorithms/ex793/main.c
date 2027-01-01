#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned pop(unsigned x){unsigned n=0;while(x){x&=x-1U;++n;}return n;}
static bool feasible(const unsigned allow[4]){bool d[16]={true};for(unsigned m=0;m<15;++m)if(d[m]){unsigned j=pop(m);for(unsigned c=0;c<4;++c){unsigned b=1U<<c;if((allow[j]&b)&&!(m&b))d[m|b]=true;}}return d[15];}
static bool ref(const unsigned a[4]){for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j)for(unsigned k=0;k<4;++k)for(unsigned l=0;l<4;++l){unsigned b=(1U<<i)|(1U<<j)|(1U<<k)|(1U<<l);if(b==15&&(a[0]&(1U<<i))&&(a[1]&(1U<<j))&&(a[2]&(1U<<k))&&(a[3]&(1U<<l)))return true;}return false;}
int main(void){for(unsigned x=0;x<65536;++x){unsigned a[4];for(unsigned i=0;i<4;++i)a[i]=(x>>(4*i))&15U;assert(feasible(a)==ref(a));}puts("65536 compatibility matrices passed.");}
