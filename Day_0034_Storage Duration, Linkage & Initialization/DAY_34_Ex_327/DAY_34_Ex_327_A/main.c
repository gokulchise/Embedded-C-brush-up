#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static void visit(unsigned depth, const unsigned *parent)
{
    unsigned local = depth;
    if (parent) assert(&local != parent && *parent == depth + 1U);
    if (depth != 0U) visit(depth - 1U, &local);
    assert(local == depth);
}
int main(void) { visit(3U, NULL); puts("Four recursive automatic instances: PASS"); }

