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

int main(void)
{
    size_t cases = 0;
    for (unsigned bits = 0; bits < 256; ++bits) {
        uint8_t p[8]; size_t pi[8];
        for (size_t i = 0; i < 8; ++i) p[i] = (uint8_t)((bits >> i) & 1U);
        prefix(p,8,pi);
        for (size_t i = 0; i < 8; ++i) {
            size_t want = 0;
            for (size_t k = 1; k <= i; ++k)
                if (!memcmp(p,p+i+1-k,k)) want = k;
            assert(pi[i] == want); ++cases;
        }
    }
    printf("%zu prefix entries verified.\n",cases);
}
