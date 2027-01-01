#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
static size_t swaps;
static void sort(int *a, size_t n)
{
    swaps = 0;
    for (size_t i = 0; i < n; ++i) {
        size_t m = i;
        for (size_t j = i+1; j < n; ++j)
            if (a[j] < a[m]) m = j;
        if (m != i) { swap(&a[i], &a[m]); ++swaps; }
    }
}

static int cmp(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}
int main(void)
{
    int a[7], ref[7];
    unsigned cases = 0, patterns = 1;
    for (size_t n = 0; n <= 7; ++n) {
        for (unsigned p = 0; p < patterns; ++p) {
            unsigned digits = p;
            for (size_t i = 0; i < n; ++i) {
                a[i] = (int)(digits % 3U) - 1;
                digits /= 3U;
            }
            memcpy(ref, a, n * sizeof *a);
            qsort(ref, n, sizeof *ref, cmp);
            sort(a, n);
            assert(swaps <= (n ? n-1 : 0));
            for (size_t i = 0; i < n; ++i) assert(a[i] == ref[i]);
            ++cases;
        }
        patterns *= 3U;
    }
    int demo[] = {5, 2, 4, 2, 1};
    sort(demo, 5);
    for (size_t i = 0; i < 5; ++i) printf("%d%s", demo[i], i == 4 ? "\n" : " ");
    printf("%u arrays match qsort; swap bound verified.\n", cases);
}
