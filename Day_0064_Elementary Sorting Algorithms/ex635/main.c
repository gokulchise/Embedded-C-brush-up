#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void order(const int *a, size_t n, size_t *idx)
{
    for (size_t i = 0; i < n; ++i) idx[i] = i;
    for (size_t i = 1; i < n; ++i) {
        size_t k = idx[i], j = i;
        while (j && a[idx[j-1]] > a[k]) { idx[j] = idx[j-1]; --j; }
        idx[j] = k;
    }
}
int main(void)
{
    unsigned cases = 0;
    for (unsigned mask = 0; mask < 256; ++mask) {
        int a[8]; size_t idx[8];
        for (size_t i=0; i<8; ++i) a[i]=(int)((mask >> i)&1U);
        for (size_t n=0; n<=8; ++n) {
            order(a,n,idx); unsigned seen=0;
            for (size_t i=0; i<n; ++i) {
                assert(idx[i]<n); unsigned bit=1U<<idx[i];
                assert(!(seen&bit)); seen|=bit;
                if (i) assert(a[idx[i-1]]<a[idx[i]] || (a[idx[i-1]]==a[idx[i]] && idx[i-1]<idx[i]));
            }
            assert(seen == (1U<<n)-1U);
            for(size_t i=0;i<8;++i) assert(a[i]==(int)((mask>>i)&1U));
            ++cases;
        }
    }
    const int a[]={40,10,30,10}; size_t idx[4]; order(a,4,idx);
    printf("Order: %zu %zu %zu %zu\n",idx[0],idx[1],idx[2],idx[3]);
    printf("%u stable permutations verified.\n",cases);
}
