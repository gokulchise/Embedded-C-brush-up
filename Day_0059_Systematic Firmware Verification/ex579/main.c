#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct { unsigned count, released[3], n; } Backend;

static bool start(Backend *b, unsigned fail_at)
{
    for (unsigned i = 0; i < 3; ++i) {
        if (i == fail_at) return false;
        ++b->count; /* Simulated acquisition succeeds. */
    }
    return true;
}

static void shutdown(Backend *b)
{
    while (b->count != 0U) {
        --b->count;
        b->released[b->n++] = b->count;
    }
}

int main(void)
{
    for (unsigned fail = 0; fail <= 3; ++fail) {
        Backend b = {0};
        bool ok = start(&b, fail);
        assert(ok == (fail == 3U));
        shutdown(&b);
        assert(b.count == 0U && b.n == fail);
        for (unsigned i = 0; i < b.n; ++i)
            assert(b.released[i] == fail - 1U - i);
        printf("Fail index %u: %u released\n", fail, b.n);
    }
}
