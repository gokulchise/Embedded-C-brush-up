#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
static void sort(int *a, size_t n)
{
    size_t lo = 0, hi = n;
    while (hi-lo > 1) {
        bool changed = false;
        for (size_t i = lo+1; i < hi; ++i)
            if (a[i-1] > a[i]) { swap(&a[i-1], &a[i]); changed = true; }
        if (!changed) break;
        --hi; changed = false;
        for (size_t i = hi-1; i > lo; --i)
            if (a[i-1] > a[i]) { swap(&a[i-1], &a[i]); changed = true; }
        if (!changed) break;
        ++lo;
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
            for (size_t i = 0; i < n; ++i) assert(a[i] == ref[i]);
            ++cases;
        }
        patterns *= 3U;
    }
    int demo[] = {5, 2, 4, 2, 1};
    sort(demo, 5);
    for (size_t i = 0; i < 5; ++i) printf("%d%s", demo[i], i == 4 ? "\n" : " ");
    printf("%u arrays match qsort.\n", cases);
}
