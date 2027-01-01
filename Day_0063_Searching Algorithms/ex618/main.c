#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t search(const int *a, size_t n, int key)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1;
        else hi = mid;
    }
    return n;
}

int main(void)
{
    int a[64];
    for (size_t i = 0; i < 64; ++i) a[i] = (int)i * 2;
    printf("Key 18: %zu; key 19: %zu\n",
           search(a, 64, 18), search(a, 64, 19));
    unsigned cases = 0;
    for (size_t n = 0; n <= 64; ++n) {
        for (int key = -1; key <= 128; ++key) {
            size_t expected = n;
            for (size_t i = 0; i < n; ++i)
                if (a[i] == key) expected = i;
            assert(search(a, n, key) == expected);
            ++cases;
        }
    }
    printf("Verified %u exact searches.\n", cases);
}
