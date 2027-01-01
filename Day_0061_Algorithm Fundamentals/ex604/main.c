#include <assert.h>
#include <stddef.h>
#include <stdio.h>

int main(void)
{
    size_t capacity = 1U, used = 0U, copies = 0U, writes = 0U;
    // Model only: no memory allocation or actual element copies.
    while (used < 1024U) {
        size_t cost = 1U;
        if (used == capacity) {
            copies += used;
            cost += used;
            capacity *= 2U;
        }
        ++used;
        ++writes;
        assert(used <= capacity);
        assert(copies == capacity - 1U);
        assert(copies + writes < 3U * used);
        if (used == 4U || used == 5U || used == 1024U) {
            printf("n=%zu cap=%zu total=%zu last=%zu\n",
                   used, capacity, copies + writes, cost);
        }
    }
    puts("1024 append prefixes verified.");
    return 0;
}
