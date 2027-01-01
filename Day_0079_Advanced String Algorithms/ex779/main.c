#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static void prefix(const uint8_t *p, size_t m, size_t *pi)
{
    if (!m) return;
    pi[0] = 0;
    for (size_t i = 1; i < m; ++i) {
        size_t j = pi[i - 1];
        while (j && p[i] != p[j]) j = pi[j - 1];
        if (p[i] == p[j]) ++j;
        pi[i] = j;
    }
}
static size_t naive(const uint8_t *a, size_t n, const uint8_t *p, size_t m)
{
    if (!m) return 0;
    if (m > n) return n;
    for (size_t i = 0; i <= n - m; ++i)
        if (memcmp(a + i, p, m) == 0) return i;
    return n;
}

static size_t kmp(const uint8_t *a,size_t n,const uint8_t *p,size_t m)
{
    if (!m) return 0;
    if (m > 8 || m > n) return n;
    size_t pi[8], j = 0; prefix(p,m,pi);
    for (size_t i=0;i<n;++i) {
        while (j && a[i]!=p[j]) j=pi[j-1];
        if (a[i]==p[j]) ++j;
        if (j==m) return i+1-m;
    }
    return n;
}
int main(void)
{
    size_t cases=0;
    for(unsigned x=0;x<256;++x) for(unsigned y=0;y<16;++y) {
        uint8_t a[8],p[4];
        for(size_t i=0;i<8;++i) a[i]=(uint8_t)((x>>i)&1U);
        for(size_t i=0;i<4;++i) p[i]=(uint8_t)((y>>i)&1U);
        for(size_t m=0;m<=4;++m) {assert(kmp(a,8,p,m)==naive(a,8,p,m));++cases;}
    }
    printf("%zu KMP/reference searches passed.\n",cases);
}
