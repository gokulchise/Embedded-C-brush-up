#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned cost(const unsigned a[9]){unsigned d[3]={0};for(unsigned r=0;r<3;++r)for(unsigned c=0;c<3;++c){unsigned v=a[r*3+c];if(!r&&!c)d[c]=v;else if(!r)d[c]=d[c-1]+v;else if(!c)d[c]+=v;else d[c]=(d[c]<d[c-1]?d[c]:d[c-1])+v;}return d[2];}
static unsigned ref(const unsigned a[9],unsigned r,unsigned c){if(r==2&&c==2)return a[8];unsigned x=r<2?ref(a,r+1,c):UINT_MAX,y=c<2?ref(a,r,c+1):UINT_MAX;return a[r*3+c]+(x<y?x:y);}
int main(void){for(unsigned m=0;m<512;++m){unsigned a[9];for(unsigned i=0;i<9;++i)a[i]=1+((m>>i)&1U);assert(cost(a)==ref(a,0,0));}puts("512 grid cost configurations: PASS");}

