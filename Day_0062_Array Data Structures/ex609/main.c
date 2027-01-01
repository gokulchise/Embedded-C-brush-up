#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

enum { CAP = 8 };
typedef struct { uint16_t data[CAP]; size_t len; } List;
static bool append(List *s, uint16_t value)
{
    if (!s || s->len >= CAP) return false;
    s->data[s->len] = value;
    ++s->len;
    return true;
}
int main(void)
{
    for (unsigned base = 0; base < 1000; ++base) {
        List s = {0};
        for (size_t i = 0; i < CAP; ++i) {
            assert(append(&s, (uint16_t)(base + i)));
            assert(s.len == i + 1);
        }
        assert(!append(&s, 9999));
        assert(s.len == CAP);
        for (size_t i = 0; i < CAP; ++i)
            assert(s.data[i] == base + i);
    }
    puts("1000 fill/reject cycles passed.");
    puts("Full list: len=8; further append rejected.");
    return 0;
}
