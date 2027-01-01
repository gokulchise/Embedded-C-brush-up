#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static size_t naive(const uint8_t *a, size_t n, const uint8_t *p, size_t m)
{
    if (!m) return 0;
    if (m > n) return n;
    for (size_t i = 0; i <= n - m; ++i)
        if (memcmp(a + i, p, m) == 0) return i;
    return n;
}

static size_t rolling(const uint8_t *a,size_t n,const uint8_t *p,size_t m)
{
    if(!m) return 0;
    if(m>n) return n;
    unsigned power=1,h=0,k=0;
    for(size_t i=0;i<m;++i){h=(3U*h+a[i])%17U;k=(3U*k+p[i])%17U;if(i+1<m)power=3U*power%17U;}
    for(size_t i=0;i<=n-m;++i){
        if(h==k && !memcmp(a+i,p,m)) return i;
        if(i<n-m) h=(3U*((h+17U-(a[i]*power)%17U)%17U)+a[i+m])%17U;
    }
    return n;
}
int main(void)
{
    const uint8_t a[]={1,18,35,2,3}; uint8_t p[]={18};
    assert(rolling(a,5,p,1)==1);
    unsigned count=0;
    for(unsigned x=0;x<256;++x) for(unsigned y=0;y<16;++y){
        uint8_t t[8],q[4];
        for(size_t i=0;i<8;++i)t[i]=(uint8_t)((x>>i)&1U);
        for(size_t i=0;i<4;++i)q[i]=(uint8_t)((y>>i)&1U);
        assert(rolling(t,8,q,4)==naive(t,8,q,4));++count;
    }
    printf("%u searches; deliberate hash collision rejected.\n",count);
}
