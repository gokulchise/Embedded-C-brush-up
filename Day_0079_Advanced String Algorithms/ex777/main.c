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

int main(void)
{
    const uint8_t a[] = {1,0,2,0,2,3}, p[] = {0,2};
    assert(naive(a, sizeof a, p, sizeof p) == 1);
    assert(naive(a, 1, p, 2) == 1);
    assert(naive(a, sizeof a, p, 0) == 0);
    const uint8_t miss[] = {3,3};
    assert(naive(a, sizeof a, miss, 2) == sizeof a);
    printf("First sync offset: %zu; binary and boundary tests passed.\n", naive(a,sizeof a,p,sizeof p));
}
