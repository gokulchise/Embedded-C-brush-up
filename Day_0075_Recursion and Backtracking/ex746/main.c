#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static bool visit(const unsigned a[4],unsigned j,unsigned used,unsigned tmp[4]){if(j==4)return true;for(unsigned c=0;c<4;++c)if((a[j]&(1U<<c))&&!(used&(1U<<c))){tmp[j]=c;if(visit(a,j+1,used|(1U<<c),tmp))return true;}return false;}
static bool assign(const unsigned a[4],unsigned out[4]){unsigned tmp[4];if(!visit(a,0,0,tmp))return false;memcpy(out,tmp,sizeof tmp);return true;}
static bool oracle(const unsigned a[4]){for(unsigned i=0;i<256;++i){unsigned used=0;bool ok=true;for(unsigned j=0;j<4;++j){unsigned bit=1U<<((i>>(2*j))&3U);if((used&bit)||!(a[j]&bit))ok=false;used|=bit;}if(ok)return true;}return false;}
int main(void){for(unsigned m=0;m<65536;++m){unsigned a[4],out[4]={9,9,9,9};for(unsigned j=0;j<4;++j)a[j]=(m>>(4*j))&15U;bool ok=assign(a,out);assert(ok==oracle(a));unsigned used=0;for(unsigned j=0;j<4;++j){if(ok){assert(out[j]<4);unsigned bit=1U<<out[j];assert((a[j]&bit)&&!(used&bit));used|=bit;}else assert(out[j]==9);}}puts("65536 compatibility matrices; uniqueness and rollback: PASS");}

