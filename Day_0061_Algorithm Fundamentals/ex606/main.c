#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

enum { N = 16 };
static size_t sort(unsigned *a, size_t n)
{
    size_t comparisons = 0U;
    for (size_t i = 1U; i < n; ++i) {
        unsigned key = a[i];
        size_t j = i;
        while (j > 0U) {
            ++comparisons;
            if (a[j - 1U] <= key) break;
            a[j] = a[j - 1U]; // Move a larger element right.
            --j;
        }
        a[j] = key;
    }
    return comparisons;
}
static bool linear(const unsigned *a, unsigned key, size_t *cost)
{
    *cost = 0U;
    for (size_t i = 0U; i < N; ++i) {
        ++*cost;
        if (a[i] == key) return true;
    }
    return false;
}
static bool binary(const unsigned *a, unsigned key, size_t *cost)
{
    size_t lo = 0U, hi = N;
    *cost = 0U;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2U;
          ++*cost;
          if (a[mid] == key) return true;
          if (a[mid] < key) lo = mid + 1U;
          else hi = mid;
     }
     return false;
}
int main(void)
{
    unsigned original[N], sorted[N];
    for (size_t i = 0U; i < N; ++i) {
        original[i] = (unsigned)(N - i);
        sorted[i] = original[i];
    }
    size_t setup = sort(sorted, N);
    assert(setup == 120U);
    for (size_t i = 0U; i < N; ++i)
        assert(sorted[i] == i + 1U && original[i] == N - i);
    size_t l, b;
    for (unsigned key = 0U; key <= N + 1U; ++key) {
        bool expected = key >= 1U && key <= N;
        assert(linear(original, key, &l) == expected);
        assert(binary(sorted, key, &b) == expected);
    }
    assert(!linear(original, 0U, &l));
    assert(!binary(sorted, 0U, &b));
    assert(l == 16U && b == 5U);
    size_t crossover = setup / (l - b) + 1U;
    for (size_t q = 0U; q <= 1000U; ++q) {
        bool sorted_wins = setup + q * b < q * l;
        assert(sorted_wins == (q >= crossover));
    }
    printf("Sort=%zu, linear miss=%zu, binary miss=%zu\n", setup,l,b);
    printf("First strictly cheaper query count: %zu\n", crossover);
    puts("18 keys and 1001 workload sizes verified.");
    return 0;
}
