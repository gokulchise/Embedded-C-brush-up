#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned min3(unsigned a,unsigned b,unsigned c){unsigned x=a<b?a:b;return x<c?x:c;}
static unsigned edit(const char *a,size_t n,const char *b,size_t m){unsigned p[9],q[9];for(size_t j=0;j<=m;++j)p[j]=(unsigned)j;for(size_t i=1;i<=n;++i){q[0]=(unsigned)i;for(size_t j=1;j<=m;++j)q[j]=min3(p[j]+1,q[j-1]+1,p[j-1]+(unsigned)(a[i-1]!=b[j-1]));memcpy(p,q,(m+1)*sizeof p[0]);}return p[m];}
static unsigned ref(const char *a,size_t n,const char *b,size_t m){if(!n)return (unsigned)m;if(!m)return (unsigned)n;return min3(ref(a,n-1,b,m)+1,ref(a,n,b,m-1)+1,ref(a,n-1,b,m-1)+(unsigned)(a[n-1]!=b[m-1]));}
int main(void){const char *s[]={"","A","AB","BA","AAA","ABBA","READ","REED"};for(size_t i=0;i<8;++i)for(size_t j=0;j<8;++j)assert(edit(s[i],strlen(s[i]),s[j],strlen(s[j]))==ref(s[i],strlen(s[i]),s[j],strlen(s[j])));printf("READ -> REED: %u; 64 pairs: PASS\n",edit("READ",4,"REED",4));}

