#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

enum { CAP = 4 };
typedef struct { unsigned d[CAP], head, n, in, out, lost; } Queue;
static void push(Queue *q, unsigned x)
{
    ++q->in;
    if (q->n == CAP) { ++q->lost; return; }
    q->d[(q->head + q->n) % CAP] = x; ++q->n;
}
static bool pop(Queue *q, unsigned *x)
{
    if (q->n == 0U) return false;
    *x = q->d[q->head]; q->head = (q->head + 1U) % CAP;
    --q->n; ++q->out; return true;
}
int main(void)
{
    for (unsigned h = 0; h < 1024; ++h) {
        Queue q = {0}; unsigned ref[CAP] = {0}, n = 0, lost = 0;
        for (unsigned i = 0; i < 10; ++i) {
             if ((h & (1U << i)) != 0U) {
                 push(&q, i);
                 if (n < CAP) ref[n++] = i; else ++lost;
             } else {
                 unsigned x = 999;
                 assert(pop(&q, &x) == (n != 0U));
                 if (n) {
                     assert(x == ref[0]); --n;
                     for (unsigned j = 0; j < n; ++j) ref[j] = ref[j+1];
                 } else assert(x == 999U);
             }
             assert(q.n == n && q.lost == lost);
             assert(q.in == q.out + q.n + q.lost);
        }
    }
    puts("1024 histories; 10240 FIFO/conservation checks passed.");
}
