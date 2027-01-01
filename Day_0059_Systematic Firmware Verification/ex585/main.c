#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#ifndef CAP
#define CAP 8
#endif
_Static_assert(CAP > 0 && CAP <= 16, "invalid capacity");
typedef struct { unsigned a[CAP], head, used; } Queue;
static bool push(Queue *q, unsigned v)
{
    if (q->used == CAP) return false;
    q->a[(q->head + q->used) % CAP] = v;
    ++q->used;
    return true;
}
static bool pop(Queue *q, unsigned *v)
{
    if (q->used == 0U) return false;
    *v = q->a[q->head];
    q->head = (q->head + 1U) % CAP;
    --q->used;
    return true;
}
int main(void)
{
    Queue q = {0}; unsigned v = 0;
    for (unsigned cycle = 0; cycle < 100; ++cycle) {
        for (unsigned i = 0; i < CAP; ++i)
            assert(push(&q, cycle * CAP + i));
        assert(!push(&q, 9999));
        for (unsigned i = 0; i < CAP; ++i) {
            assert(pop(&q, &v));
            assert(v == cycle * CAP + i);
        }
        assert(!pop(&q, &v));
    }
    printf("CAP=%d: 100 FIFO cycles passed.\n", CAP);
}
