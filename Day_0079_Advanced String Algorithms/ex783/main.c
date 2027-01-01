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

static size_t period(const uint8_t *a,size_t n)
{
    if(!n || n>8)return 0;
    size_t pi[8];prefix(a,n,pi);size_t p=n-pi[n-1];return n%p==0?p:n;
}
int main(void)
{
    unsigned cases=0;
    for(unsigned x=0;x<256;++x){uint8_t a[8];for(size_t i=0;i<8;++i)a[i]=(uint8_t)((x>>i)&1U);
        for(size_t n=1;n<=8;++n){size_t k;
            for(k=1;k<=n;++k){bool ok=n%k==0;for(size_t j=k;j<n;++j)if(a[j]!=a[j%k])ok=false;if(ok)break;}
            assert(period(a,n)==k);++cases;
        }
    }
    printf("%u exact-period cases passed.\n",cases);
}
