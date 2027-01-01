#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t equal_pairs(const unsigned *a, size_t n,
                           size_t *comparisons)
{
    size_t matches = 0U;
    *comparisons = 0U;
    for (size_t i = 0U; i < n; ++i) {
        for (size_t j = i + 1U; j < n; ++j) {
            ++*comparisons;
            if (a[i] == a[j]) ++matches;
        }
    }
    return matches;
}
int main(void)
{
    unsigned a[256] = {0};
    for (size_t n = 0U; n <= 256U; ++n) {
        size_t c;
        size_t expected = n < 2U ? 0U : n * (n - 1U) / 2U;
        assert(equal_pairs(a, n, &c) == expected);
        assert(c == expected);
        if (n == 4U || n == 8U || n == 256U)
            printf("n=%zu pairs=%zu\n", n, c);
    }
    unsigned distinct[] = {1U, 2U, 3U, 4U};
    size_t c;
    assert(equal_pairs(distinct, 4U, &c) == 0U && c == 6U);
    puts("258 input cases passed.");
    return 0;
}
