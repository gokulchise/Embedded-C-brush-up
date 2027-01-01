#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static void reverse(uint16_t *a, size_t n)
{
    for (size_t i = 0U; i < n / 2U; ++i) {
        uint16_t tmp = a[i];
        a[i] = a[n - 1U - i];
        a[n - 1U - i] = tmp;
    }
}
static void reverse_copy(const uint16_t *src, uint16_t *dst, size_t n)
{
    for (size_t i = 0U; i < n; ++i) dst[i] = src[n - 1U - i];
}
int main(void)
{
    uint16_t src[128], dst[128], inplace[128];
    for (size_t n = 0U; n <= 128U; ++n) {
        for (size_t i = 0U; i < n; ++i) {
            src[i] = (uint16_t)i;
            inplace[i] = src[i];
        }
        reverse_copy(src, dst, n);
        reverse(inplace, n);
        for (size_t i = 0U; i < n; ++i) {
            assert(dst[i] == n - 1U - i && inplace[i] == dst[i]);
            assert(src[i] == i); // Copy preserves original.
        }
    }
    printf("128 elements: output=%zu bytes, swap=%zu bytes\n",
           sizeof dst, sizeof(uint16_t));
    puts("129 sizes passed.");
    return 0;
}
