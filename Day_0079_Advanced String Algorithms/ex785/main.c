#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static bool match(const char *s,size_t n,const char *p,size_t m)
{
    if(n>8||m>8)return false;
    bool d[9]={true};
    for(size_t j=1;j<=m;++j)d[j]=d[j-1]&&p[j-1]=='*';
    for(size_t i=1;i<=n;++i){bool diag=d[0];d[0]=false;
        for(size_t j=1;j<=m;++j){bool old=d[j];d[j]=p[j-1]=='*'?(d[j]||d[j-1]):(diag&&(p[j-1]=='?'||p[j-1]==s[i-1]));diag=old;}}
    return d[m];
}
static bool ref(const char *s,size_t n,const char *p,size_t m)
{
    if(!m)return !n;
    if(*p=='*')return ref(s,n,p+1,m-1)||(n&&ref(s+1,n-1,p,m));
    return n&&(*p=='?'||*p==*s)&&ref(s+1,n-1,p+1,m-1);
}
int main(void)
{
    unsigned cases=0;
    for(unsigned x=0;x<16;++x)for(unsigned y=0;y<256;++y){char s[4],p[4];for(size_t i=0;i<4;++i){s[i]="AB"[(x>>i)&1U];p[i]="AB?*"[(y>>(2*i))&3U];}
        for(size_t n=0;n<=4;++n)for(size_t m=0;m<=4;++m){assert(match(s,n,p,m)==ref(s,n,p,m));++cases;}}
    printf("%u wildcard/reference cases passed.\n",cases);
}
