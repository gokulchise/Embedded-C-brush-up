#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned lcs(const char *a,size_t n,const char *b,size_t m){unsigned d[9][9]={0};for(size_t i=1;i<=n;++i)for(size_t j=1;j<=m;++j)d[i][j]=a[i-1]==b[j-1]?d[i-1][j-1]+1:(d[i-1][j]>d[i][j-1]?d[i-1][j]:d[i][j-1]);return d[n][m];}
static unsigned oracle(const char *a,size_t n,const char *b,size_t m){unsigned best=0;for(unsigned mask=0;mask<(1U<<n);++mask){size_t j=0;unsigned count=0;bool ok=true;for(size_t i=0;i<n;++i)if(mask&(1U<<i)){while(j<m&&b[j]!=a[i])++j;if(j==m){ok=false;break;}++j;++count;}if(ok&&count>best)best=count;}return best;}
int main(void){for(unsigned x=0;x<32;++x)for(unsigned y=0;y<32;++y){char a[5],b[5];for(unsigned i=0;i<5;++i){a[i]=(x&(1U<<i))?'A':'B';b[i]=(y&(1U<<i))?'A':'B';}assert(lcs(a,5,b,5)==oracle(a,5,b,5));}puts("1024 binary trace pairs: PASS");}

